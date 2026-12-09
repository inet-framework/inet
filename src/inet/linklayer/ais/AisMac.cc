// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/ais/AisMac.h"

#include "inet/common/lifecycle/ModuleOperations.h"
#include "inet/common/ModuleAccess.h"
#include "inet/common/ProtocolTag_m.h"
#include "inet/common/packet/chunk/BytesChunk.h"
#include "inet/common/socket/SocketTag_m.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IInterference.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/INoise.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IPropagation.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"

namespace inet::ais {

using namespace physicallayer;

Define_Module(AisMac);

namespace {

constexpr int NOMINAL_CHANNEL_A = 161975000;
constexpr int NOMINAL_CHANNEL_B = 162025000;
constexpr int FRAME_SECONDS = 60;
constexpr int REGION_LIFETIME_SECONDS = 86400;

const simsignal_t candidateSetEvaluatedSignal = cComponent::registerSignal("candidateSetEvaluated");
const simsignal_t candidateCountSignal = cComponent::registerSignal("candidateCount");
const simsignal_t evaluatedFrequencySignal = cComponent::registerSignal("evaluatedFrequency");
const simsignal_t selectedFrequencySignal = cComponent::registerSignal("selectedFrequency");
const simsignal_t selectedReusePrioritySignal = cComponent::registerSignal("selectedReusePriority");
const simsignal_t selectedFrequencyOccupiedSignal = cComponent::registerSignal("selectedFrequencyOccupied");
const simsignal_t evaluatedFrameSignal = cComponent::registerSignal("evaluatedFrame");
const simsignal_t occupancyFrequencyASignal = cComponent::registerSignal("occupancyFrequencyA");
const simsignal_t occupancyFrequencyBSignal = cComponent::registerSignal("occupancyFrequencyB");
const simsignal_t knownOccupiedSlotCountSignal = cComponent::registerSignal("knownOccupiedSlotCount");
const simsignal_t congestionStateChangedSignal = cComponent::registerSignal("congestionStateChanged");
const simsignal_t baseStationObservedSignal = cComponent::registerSignal("aisBaseStationObserved");

int frameSlot(int64_t slot)
{
    const auto remainder = slot % AIS_SLOTS_PER_FRAME;
    return remainder < 0 ? remainder + AIS_SLOTS_PER_FRAME : remainder;
}

bool hasPosition(int longitude, int latitude)
{
    return std::abs(longitude) <= 108000000 && std::abs(latitude) <= 54000000;
}

double distanceNm(int fromLongitude, int fromLatitude, int toLongitude, int toLatitude)
{
    if (!hasPosition(fromLongitude, fromLatitude) || !hasPosition(toLongitude, toLatitude))
        return INFINITY;
    const double unitsToRadians = M_PI / (180 * 600000);
    const auto firstLatitude = fromLatitude * unitsToRadians;
    const auto secondLatitude = toLatitude * unitsToRadians;
    const auto deltaLatitude = (toLatitude - fromLatitude) * unitsToRadians;
    const auto deltaLongitude = (toLongitude - fromLongitude) * unitsToRadians;
    const auto a = std::pow(std::sin(deltaLatitude / 2), 2) +
        std::cos(firstLatitude) * std::cos(secondLatitude) * std::pow(std::sin(deltaLongitude / 2), 2);
    return (6371008.8 / 1852) * 2 * std::asin(std::sqrt(std::clamp(a, 0.0, 1.0)));
}

} // namespace

AisMac::~AisMac()
{
    cancelAndDelete(scheduler);
    cancelAndDelete(radioRelease);
    cancelAndDelete(sensing);
}

void AisMac::initialize(int stage)
{
    if (stage == INITSTAGE_LOCAL) {
        const auto profileName = par("profile").stdstringValue();
        if (profileName == "classA")
            profile = CLASS_A;
        else if (profileName == "classBSo")
            profile = CLASS_B_SO;
        else if (profileName == "classBCs")
            profile = CLASS_B_CS;
        else if (profileName == "shore")
            profile = SHORE;
        if (profile != SCRIPTED)
            reporting = check_and_cast<AisReporting *>(getModuleByPath(par("reportingModule")));
        if (isMobile()) {
            reporting->subscribe("staticDataChanged", this);
            const auto mobility = reporting->getModuleByPath(reporting->par("mobilityModule"));
            mobility->subscribe(IMobility::mobilityStateChangedSignal, this);
        }
        const auto port = getModuleByPath(par("radioPortModule"));
        for (int channel = 0; channel < 2; ++channel)
            receivers[channel] = check_and_cast<AisTunableRadio *>(port->getSubmodule("receiver", channel));
        const auto coordinatorPath = par("transmissionCoordinatorModule").stdstringValue();
        if (!coordinatorPath.empty())
            transmissionCoordinator = check_and_cast<IAisTransmissionCoordinator *>(getModuleByPath(coordinatorPath.c_str()));
        directUtc = par("directUtc") && !isCarrierSense();
        preferReservedBroadcastAccess = par("preferReservedBroadcastAccess").boolValue();
        scheduler = new cMessage("AIS access", PLAN);
        scheduler->setSchedulingPriority(10);
        radioRelease = new cMessage("AIS receive resume");
        radioRelease->setSchedulingPriority(-1);
        sensing = new cMessage("AIS receive power sample");
        reportTransmittedSignal = registerSignal("reportTransmitted");
        frameRejectedSignal = registerSignal("frameRejected");
        carrierBusySignal = registerSignal("carrierBusy");
    }
    OperationalBase::initialize(stage);
}

bool AisMac::isModuleStartStage(int stage) const
{
    return stage == ModuleStartOperation::STAGE_LINK_LAYER;
}

bool AisMac::isModuleStopStage(int stage) const
{
    return stage == ModuleStopOperation::STAGE_LINK_LAYER;
}

void AisMac::handleStartOperation(LifecycleOperation *operation)
{
    start();
}

void AisMac::handleStopOperation(LifecycleOperation *operation)
{
    stop();
}

void AisMac::handleCrashOperation(LifecycleOperation *operation)
{
    stop();
}

simtime_t AisMac::atSlot(int64_t slot) const
{
    // One slot is exactly 2/75 seconds. Round the fractional ticks once.
    const auto remainder = (slot % 75 + 75) % 75;
    const auto scale = SimTime::getScale();
    const auto ticks = 2 * remainder * (scale / 75) + (2 * remainder * (scale % 75) + 37) / 75;
    return clockAnchor + SimTime(2 * ((slot - remainder) / 75), SIMTIME_S) + SimTime::fromRaw(ticks);
}

int64_t AisMac::slotAt(simtime_t time) const
{
    auto slot = int64_t(std::floor((time - clockAnchor).dbl() * AIS_SLOTS_PER_FRAME / FRAME_SECONDS));
    if (atSlot(slot + 1) <= time)
        ++slot;
    else if (atSlot(slot) > time)
        --slot;
    return slot;
}

void AisMac::start()
{
    synchronization = directUtc ? 0 : 3;
    synchronizationPeer = 0;
    synchronizationSource = SynchronizationSource::NONE;
    const auto epochOffset = directUtc ? std::fmod(par("utcEpoch").doubleValue(), 60.0) : 0;
    clockAnchor = directUtc ? SimTime(-epochOffset) :
        SimTime(par("initialPhase").doubleValue()) - aisBitTime(par("initialSlot").intValue() * AIS_BITS_PER_SLOT);
    internalClockAnchor = clockAnchor;
    peerAdjustedClock = false;
    busyUntil = simTime();
    readyTime = simTime() + (isMobile() ? SimTime(60) : SIMTIME_ZERO);
    entryUntil = readyTime + SimTime(60);
    partBPending = partBUpdatePending = false;
    announcedStaticSlot = -1;
    sentFirstPosition = false;
    supplementalRemaining = 0;
    positionChannel = staticChannel = 0;
    broadcastChannel = 0;
    allowanceFrame = -1;
    allowanceUsed = 0;
    lastOwnSlot = slotAt(simTime()) - 10;
    nominalStatic = simTime() + (profile == CLASS_A ? SimTime(360) : SimTime(365));
    nominalManufacturer = simTime() + SimTime(660);
    nextReservation = simTime();
    lastCongestionFrame = -1;
    quietFrames = busyFrames = 0;
    changingCourse = congested = false;
    positionCourseRate = false;
    anchorDraggingSince = SIMTIME_ZERO;
    congestionChangedAt = SIMTIME_ZERO;
    quieterSince = slowerSince = lastQualification = assignmentExpiry = quietUntil = lastPhaseSource = SIMTIME_ZERO;
    assignedSlotIncrement = assignedSlotFrames = 0;
    assigned = false;
    txMode = 0;
    lastPowerSample = simTime();
    if (isMobile())
        updateRegion();
    if (profile == SCRIPTED)
        return;
    if (profile == SHORE) {
        loadShoreReservations();
        loadCommands();
    }
    positionInterval = getReportingInterval(false, &classBSoNominalInterval);
    nominalPosition = readyTime + (isCarrierSense() ? SimTime(5) : SIMTIME_ZERO);
    schedulePlan(readyTime);
    if (isMobile())
        scheduleAt(simTime() + (isCarrierSense() ? aisBitTime(AIS_BITS_PER_SLOT) : SimTime(1)), sensing);
}

void AisMac::stop()
{
    applicationSocket.reset();
    applicationRequests.clear();
    broadcastReservation.reset();
    applicationAccess = NO_BROADCAST;
    ratdma.clear();
    cancelEvent(scheduler);
    cancelEvent(radioRelease);
    cancelEvent(sensing);
    slots.clear();
    baseTimeoutZeroTargets.clear();
    observedEquipmentBlocks.clear();
    peers.clear();
    reusedUntil.clear();
    commands.clear();
    pendingCommand = nullptr;
    clearPositionMigration();
    announcedSlots = {-1, -1};
    for (auto& allocations : ownSlots)
        allocations.clear();
    for (auto& allocations : retiringSlots)
        allocations.clear();
    for (auto& samples : noiseSamples)
        samples.clear();
    phaseSamples.clear();
    headingSamples.clear();
    courseSamples.clear();
}

void AisMac::schedulePlan(simtime_t time)
{
    if (applicationAccess)
        finishBroadcast(AIS_INTERRUPTED);
    ratdma.clear();
    scheduler->setKind(PLAN);
    scheduleAt(std::max(time, simTime()), scheduler);
}

bool AisMac::isFree(int channel, int64_t slot, int span) const
{
    if (atSlot(slot) < busyUntil || (channel != lastOwnChannel && std::abs(slot - lastOwnSlot) <= 1))
        return false;
    if (isCarrierSense())
        return !slots.hasShoreReservation(frequencies[channel], slot, span);
    for (int i = 0; i < span; ++i)
        if (slots.find(frequencies[channel], slot + i))
            return false;
    return true;
}

AisMac::Candidate AisMac::classifyCandidate(int channel, int64_t slot, int span, const AisReporting::Motion& own, bool randomAccess,
                                            bool useOwnBroadcast) const
{
    enum Use { FREE, AVAILABLE, UNAVAILABLE };
    Candidate candidate{slot};
    if (atSlot(slot) < busyUntil || (channel != lastOwnChannel && std::abs(slot - lastOwnSlot) <= 1) ||
        (!useOwnBroadcast && conflictsWithBroadcastReservation(channel, slot, span)))
        return candidate;
    if (randomAccess && applicationAccess == BROADCAST_RATDMA && !isApplicationCandidate(channel, slot, applicationBoundary))
        return candidate;
    std::array<Use, 2> use{FREE, FREE};
    std::array<std::vector<std::pair<uint32_t, int64_t>>, 2> peersByBand;
    const auto nowSlot = slotAt(simTime());
    for (int i = 0; i < span; ++i) {
        for (int band = 0; band < 2; ++band) {
            const auto *allocations = slots.find(frequencies[band], slot + i);
            if (!allocations)
                continue;
            for (const auto& allocation : *allocations) {
                const auto peer = peers.find(allocation.mmsi);
                const auto distance = peer == peers.end() ? INFINITY :
                    distanceNm(own.longitude, own.latitude, peer->second.longitude, peer->second.latitude);
                if (std::isfinite(distance) && distance > 120 && !allocation.shore)
                    continue;
                const auto reused = reusedUntil.find(allocation.mmsi);
                const auto evaluatedSlot = randomAccess ? slot + i : nowSlot;
                if (allocation.shore || !std::isfinite(distance) ||
                    (reused != reusedUntil.end() && reused->second > evaluatedSlot))
                    use[band] = UNAVAILABLE;
                else {
                    use[band] = std::max(use[band], AVAILABLE);
                    candidate.distance = std::min(candidate.distance, distance);
                    peersByBand[band].emplace_back(allocation.mmsi, evaluatedSlot);
                }
            }
        }
    }
    // M.1371-6 A2-4.4.1 Rules 1–5, following slots free on both bands.
    static constexpr int priority[3][3] = {{0, 1, 4}, {2, 3, 5}, {-1, -1, -1}};
    candidate.priority = priority[use[channel]][use[1 - channel]];
    if (randomAccess && applicationAccess == BROADCAST_RATDMA && profile == CLASS_B_SO && candidate.priority != 0)
        candidate.priority = -1;
    if (candidate.priority > 0 && !hasPosition(own.longitude, own.latitude))
        candidate.priority = -1;
    for (int band = 0; band < 2; ++band)
        if (!randomAccess || use[band] == AVAILABLE)
            candidate.peers.insert(candidate.peers.end(), peersByBand[band].begin(), peersByBand[band].end());
    return candidate;
}

int64_t AisMac::selectSlot(SelectionPurpose purpose, int channel, int64_t first, int64_t last, int span,
                           std::vector<int64_t> *candidateSlots, bool protectOwn)
{
    const auto own = reporting->getMotion();
    std::vector<Candidate> free, reuse;
    for (auto slot = first; slot <= last; ++slot) {
        if (protectOwn && hasOwnReservation(channel, slot, span))
            continue;
        auto candidate = classifyCandidate(channel, slot, span, own, purpose == SelectionPurpose::RANDOM_ACCESS);
        if (candidate.priority == 0)
            free.push_back(std::move(candidate));
        else if (candidate.priority > 0)
            reuse.push_back(std::move(candidate));
    }
    if (free.size() < 4) {
        std::stable_sort(reuse.begin(), reuse.end(), [](const auto& a, const auto& b) {
            return a.priority != b.priority ? a.priority < b.priority : a.distance > b.distance;
        });
        for (auto& candidate : reuse) {
            if (free.size() >= 4)
                break;
            free.push_back(std::move(candidate));
        }
    }
    const Candidate *selected = nullptr;
    if (!free.empty() && candidateSlots) {
        candidateSlots->reserve(free.size());
        for (const auto& candidate : free)
            candidateSlots->push_back(candidate.slot);
        std::sort(candidateSlots->begin(), candidateSlots->end());
    }
    else if (!free.empty()) {
        selected = &free[intuniform(0, free.size() - 1)];
        if (!protectOwn)
            for (const auto& peer : selected->peers)
                reusedUntil.insert_or_assign(peer.first, selected->slot + AIS_SLOTS_PER_FRAME);
        emit(selectedFrequencySignal, intval_t(frequencies[channel]));
        emit(selectedReusePrioritySignal, intval_t(selected->priority));
        emit(selectedFrequencyOccupiedSignal, !isFree(channel, selected->slot, span));
    }
    emit(evaluatedFrequencySignal, intval_t(frequencies[channel]));
    emit(candidateCountSignal, intval_t(free.size()));
    if (mayHaveListeners(candidateSetEvaluatedSignal)) {
        std::map<int64_t, int> priorities;
        for (const auto& candidate : free)
            priorities.emplace(candidate.slot, candidate.priority);
        CandidateSetObservation observation(purpose, frequencies[channel], first, last, span, std::move(priorities),
                                            selected ? std::optional<int64_t>(selected->slot) : std::nullopt);
        emit(candidateSetEvaluatedSignal, &observation);
    }
    return free.empty() ? -1 : candidateSlots ? candidateSlots->front() : selected->slot;
}

int64_t AisMac::getFixedShoreSlot(int message, int channel, simtime_t now, simtime_t due) const
{
    const auto first = slotAt(std::max(due, now)) + 1;
    const int shoreSlot = par("shoreSlot").intValue();
    const auto cadence = message == 4 ? int(std::lround(positionInterval.dbl() * AIS_SLOTS_PER_FRAME / FRAME_SECONDS)) : 125;
    const auto phase = (message == 4 ? shoreSlot : shoreSlot + 4 + channel * 2) % cadence;
    return first + (phase - (first % cadence) + cadence) % cadence;
}

AisMac::ReportPlan AisMac::getReportPlan(simtime_t now, std::optional<simtime_t> position, std::optional<simtime_t> supplemental) const
{
    const auto currentSlot = slotAt(now);
    ReportPlan plan;
    plan.channel = positionChannel;
    auto due = position.value_or(nominalPosition);
    int positionBand = positionChannel;
    int64_t positionSlot = -1;
    int64_t positionNominal = -1;
    if (!position && positionMigration) {
        int64_t nextSlot = -1;
        for (int band = 0; band < 2; ++band) {
            const auto& next = positionMigration->next[band];
            const auto planned = next.slot < 0 ? next.nominal : next.slot;
            if (next.nominal >= 0 && (nextSlot < 0 || planned < nextSlot)) {
                nextSlot = planned;
                positionBand = band;
                positionSlot = next.slot;
                positionNominal = next.nominal;
            }
        }
        if (nextSlot >= 0)
            due = atSlot(nextSlot);
    }
    else if ((!position && positionMigrationRequested) ||
             (useMigratedReservations && !assigned && ownSlots[positionChannel].upper_bound(currentSlot) != ownSlots[positionChannel].end())) {
        for (int band = 0; band < 2; ++band) {
            const auto next = ownSlots[band].upper_bound(currentSlot);
            if (next != ownSlots[band].end() && (positionSlot < 0 || next->first < positionSlot)) {
                positionBand = band;
                positionSlot = next->first;
            }
            if (announcedSlots[band] > currentSlot && (positionSlot < 0 || announcedSlots[band] < positionSlot)) {
                positionBand = band;
                positionSlot = announcedSlots[band];
            }
        }
    }
    if (positionSlot >= 0)
        due = atSlot(positionSlot);
    plan.positionDue = due;
    if (profile == SHORE) {
        if (nextReservation < due &&
            getFixedShoreSlot(20, staticChannel, now, nextReservation) < getFixedShoreSlot(4, positionChannel, now, due)) {
            plan.message = 20;
            due = nextReservation;
            plan.channel = staticChannel;
        }
        if (!commands.empty() && commands.front().due <= due) {
            due = commands.front().due;
            plan.command = commands.front().payload;
            plan.channel = getCommandChannel(commands.front());
            plan.message = plan.command->getMessageId();
        }
        if (plan.message == 0)
            plan.message = 4;
    }
    else if (profile == CLASS_A && nominalManufacturer < std::min(nominalStatic, due)) {
        due = nominalManufacturer;
        plan.message = 24;
        plan.part = 1;
        plan.channel = staticChannel;
    }
    else if (profile == CLASS_A && changingCourse && (supplemental || supplementalRemaining > 0) &&
             supplemental.value_or(supplementalPosition) < due) {
        due = supplemental.value_or(supplementalPosition);
        plan.message = 3;
    }
    else if (partBPending && partBDeadline >= now && partBDue <= due) {
        due = partBDue;
        plan.message = 24;
        plan.part = 1;
        plan.channel = staticChannel;
    }
    else if (partBUpdatePending && (!isCarrierSense() || sentFirstPosition)) {
        due = now;
        plan.message = 24;
        plan.part = 1;
        plan.channel = staticChannel;
        plan.update = true;
    }
    else if ((!isCarrierSense() || sentFirstPosition) && nominalStatic < due) {
        due = nominalStatic;
        plan.message = profile == CLASS_A ? 5 : 24;
        plan.channel = staticChannel;
        if (announcedStaticSlot >= currentSlot + 1) {
            due = atSlot(announcedStaticSlot) - aisBitTime(AIS_BITS_PER_SLOT);
            plan.channel = announcedStaticChannel;
        }
    }
    else {
        plan.message = profile == CLASS_A ? 1 : 18;
        plan.channel = positionBand;
        plan.positionSlot = positionSlot;
        plan.positionNominal = positionNominal;
    }

    int64_t retiring = -1;
    if ((assigned && assignedSlotIncrement != 0 && txMode == 0) || drainingPositionReservations) {
        for (int channel = 0; channel < 2; ++channel) {
            const auto& releases = retiringSlots[channel];
            const auto next = releases.lower_bound(currentSlot + 1);
            if (next != releases.end() && atSlot(*next) <= due && (!assigned || *next != firstAssignedSlot)) {
                retiring = *next;
                due = atSlot(retiring);
                plan.channel = channel;
                plan.message = profile == CLASS_A ? 1 : 18;
                plan.part = 0;
                plan.update = false;
                plan.retirement = true;
            }
        }
    }
    else if (positionMigration) {
        for (int band = 0; band < 2; ++band) {
            const auto next = ownSlots[band].upper_bound(currentSlot);
            const auto target = positionMigration->next[band];
            const auto otherSlot = positionMigration->next[1 - band].slot;
            if (next != ownSlots[band].end() && target.nominal >= 0 &&
                next->first < (target.slot < 0 ? target.nominal - positionMigration->increment / 20 : target.slot) &&
                (otherSlot < 0 || std::abs(next->first - otherSlot) > 1) &&
                atSlot(next->first) < due) {
                retiring = next->first;
                due = atSlot(retiring);
                plan.channel = band;
                plan.message = profile == CLASS_A ? 1 : 18;
                plan.part = 0;
                plan.update = false;
                plan.retirement = true;
                plan.positionSlot = -1;
                plan.positionNominal = -1;
            }
        }
    }
    if (txMode != 0)
        plan.channel = txMode - 1;
    plan.retiring = retiring;
    plan.due = due;
    plan.offset = isCarrierSense() ? std::min(plan.message == 18 ? positionInterval / 6 : SimTime(5), SimTime(5)) : SIMTIME_ZERO;
    return plan;
}

void AisMac::scheduleReport()
{
    expireApplicationRequests();
    if (!applicationRequests.empty() && tryPlanApplication(getReportPlan(simTime()).planningTime()))
        return;
    updateTiming();
    if (isMobile())
        updateRegion();
    const auto now = simTime();
    const auto currentSlot = slotAt(now);
    if (positionMigration) {
        for (int band = 0; band < 2; ++band) {
            auto& target = positionMigration->next[band];
            const auto increment = positionMigration->increment;
            if (target.nominal >= 0 && target.slot <= currentSlot && currentSlot + 1 >= target.nominal - increment / 20) {
                const auto missed = currentSlot - target.nominal - increment / 20;
                const auto nominal = missed < 0 ? target.nominal : target.nominal + (missed / increment + 1) * increment;
                target = selectMigrationSlot(band, nominal, increment, currentSlot + 1);
            }
        }
    }
    slots.expireBefore(currentSlot - 2 * AIS_SLOTS_PER_FRAME);
    for (auto target = baseTimeoutZeroTargets.begin(); target != baseTimeoutZeroTargets.end();)
        target = target->second < currentSlot ? baseTimeoutZeroTargets.erase(target) : std::next(target);
    observedEquipmentBlocks.erase(std::remove_if(observedEquipmentBlocks.begin(), observedEquipmentBlocks.end(),
        [&](const auto& block) { return block.expiry <= currentSlot; }), observedEquipmentBlocks.end());
    if (partBPending && partBDeadline < now)
        partBPending = false;
    if (now < readyTime || now < quietUntil) {
        if (isCarrierSense() && now < quietUntil) {
            while (nominalPosition < quietUntil)
                nominalPosition += positionInterval;
            while (nominalStatic < quietUntil)
                nominalStatic += SimTime(360);
            if (partBPending && partBDeadline < quietUntil)
                partBPending = false;
        }
        schedulePlan(std::max(readyTime, quietUntil));
        return;
    }
    const auto plan = getReportPlan(now);
    pendingCommand = plan.command;
    pendingPart = plan.part;
    pendingUpdate = plan.update;
    pendingRetirement = plan.retirement;
    pendingAssignedSlot = false;
    pendingMessage = plan.message;
    pendingChannel = plan.channel;
    if ((assigned && assignedSlotIncrement != 0 && txMode == 0) || drainingPositionReservations)
        for (auto& releases : retiringSlots)
            releases.erase(releases.begin(), releases.lower_bound(currentSlot + 1));
    if (drainingPositionReservations && retiringSlots[0].empty() && retiringSlots[1].empty())
        drainingPositionReservations = false;

    const auto due = plan.due;
    const auto offset = plan.offset;
    const auto retiring = plan.retiring;
    const auto span = pendingMessage == 5 ? 2 : 1;
    pendingSpan = span;
    pendingNominalSlot = plan.positionNominal;
    if (plan.planningTime() > now) {
        schedulePlan(plan.planningTime());
        return;
    }
    auto first = std::max(slotAt(std::max(due - offset, now)) + 1, currentSlot + 1);
    if (pendingRetirement) {
        pendingSlot = retiring;
    }
    else if (plan.positionSlot >= 0) {
        pendingSlot = plan.positionSlot;
    }
    else if (plan.positionNominal >= 0) {
        const auto end = plan.positionNominal + positionMigration->increment / 20;
        schedulePlan(atSlot(end));
        return;
    }
    else if (profile == SHORE && (pendingMessage == 4 || pendingMessage == 20))
        pendingSlot = getFixedShoreSlot(pendingMessage, pendingChannel, now, due);
    else if (isCarrierSense()) {
        candidates.clear();
        const auto last = std::max(first, slotAt(due + offset));
        for (auto slot = first; slot <= last; ++slot)
            if (isFree(pendingChannel, slot, span))
                candidates.push_back(slot);
        for (int i = 0; i < 10 && size_t(i) < candidates.size(); ++i)
            std::swap(candidates[i], candidates[intuniform(i, candidates.size() - 1)]);
        if (candidates.size() > 10)
            candidates.resize(10);
        std::sort(candidates.begin(), candidates.end());
        candidateIndex = 0;
        scheduleCandidate();
        return;
    }
    else if ((pendingMessage == 1 || pendingMessage == 18) && assignedSlotIncrement != 0 && firstAssignedSlot >= 0) {
        pendingAssignedSlot = true;
        pendingSlot = firstAssignedSlot;
        while (pendingSlot < first)
            pendingSlot += assignedSlotIncrement;
    }
    else if ((pendingMessage == 1 || pendingMessage == 18) && announcedSlots[pendingChannel] >= currentSlot + 1) {
        pendingSlot = announcedSlots[pendingChannel];
        announcedSlots[pendingChannel] = -1;
    }
    else if ((pendingMessage == 5 || pendingMessage == 24) && pendingPart == 0 &&
        announcedStaticSlot >= currentSlot + 1 && announcedStaticChannel == pendingChannel) {
        pendingSlot = announcedStaticSlot;
        announcedStaticSlot = -1;
    }
    else if (pendingMessage == 5 || pendingMessage == 24 || pendingCommand) {
        // A2-3.3.4.2.1 gives unscheduled traffic a 150-slot selection interval.
        auto randomAccessEnd = first + 149;
        const bool protectPosition = positionMigration || useMigratedReservations;
        if (isMobile() && plan.positionDue > now) {
            const auto switchingGuard = protectPosition ? 1 : 0;
            randomAccessEnd = std::min(randomAccessEnd, slotAt(plan.positionDue) - span - switchingGuard);
        }
        if (pendingMessage == 24 && pendingPart == 1 && partBPending && !pendingUpdate)
            randomAccessEnd = std::min(randomAccessEnd, slotAt(partBDeadline));
        std::vector<int64_t> eligible;
        pendingSlot = selectSlot(SelectionPurpose::RANDOM_ACCESS, pendingChannel, first, randomAccessEnd, span,
            &eligible, protectPosition);
        if (pendingSlot >= 0) {
            ratdma.start(std::move(eligible), randomAccessEnd);
            scheduleRandomAccess();
            return;
        }
    }
    else {
        const auto window = (pendingMessage == 1 || pendingMessage == 3 || pendingMessage == 18) ?
            (positionInterval > SimTime(30) ? 8 :
                std::clamp(int64_t(positionInterval.dbl() * AIS_SLOTS_PER_FRAME / 600), int64_t(4), int64_t(150))) : 149;
        auto& allocations = ownSlots[pendingChannel];
        allocations.erase(allocations.begin(), allocations.lower_bound(currentSlot + 1));
        if ((pendingMessage == 1 || pendingMessage == 18) && !allocations.empty() &&
            allocations.begin()->first <= first + window)
            pendingSlot = allocations.begin()->first;
        else {
            const bool protectPosition = positionMigration || useMigratedReservations;
            const bool supplemental = protectPosition && pendingMessage == 3 && plan.positionDue > now;
            const auto last = supplemental ? std::min(first + window, slotAt(plan.positionDue) - 2) : first + window;
            pendingSlot = selectSlot(SelectionPurpose::CURRENT_REPORT, pendingChannel, first, last, span, nullptr, protectPosition);
            if (supplemental && pendingSlot < 0) {
                supplementalPosition = plan.positionDue + aisBitTime(2 * AIS_BITS_PER_SLOT);
                schedulePlan(now);
                return;
            }
        }
        if (pendingMessage == 1 || pendingMessage == 18)
            pendingNominalSlot = first;
        if (pendingMessage == 24 && pendingPart == 1 && profile != CLASS_A && !pendingUpdate &&
            pendingSlot >= 0 && atSlot(pendingSlot) > partBDeadline) {
            partBPending = false;
            schedulePlan(simTime());
            return;
        }
    }
    if (pendingSlot < 0) {
        deferReport(std::max(now, due));
        return;
    }
    scheduler->setKind(TRANSMIT);
    scheduleAt(atSlot(pendingSlot), scheduler);
}

void AisMac::deferReport(simtime_t time)
{
    if (pendingCommand) {
        pendingCommand = nullptr;
        commands.pop_front();
    }
    else if (pendingMessage == 5 || (pendingMessage == 24 && pendingPart == 0))
        nominalStatic = time + SimTime(360);
    else if (pendingMessage == 24 && pendingUpdate)
        partBUpdatePending = false;
    else if (pendingMessage == 24 && profile == CLASS_A)
        nominalManufacturer = time + SimTime(86400);
    else if (pendingMessage == 24)
        partBPending = false;
    const auto retry = time + SimTime(1);
    if ((positionMigration || useMigratedReservations) && (pendingMessage == 5 || pendingMessage == 24))
        schedulePlan(std::min(retry, getReportPlan(simTime()).planningTime()));
    else
        schedulePlan(retry);
}

void AisMac::attemptRandomAccess()
{
    if (!applicationAccess && pendingCommand && getCommandChannel(commands.front()) != pendingChannel) {
        schedulePlan(simTime());
        return;
    }
    if (applicationAccess) {
        reconsiderApplicationAccess();
        if (!applicationAccess)
            return;
    }
    if (!refreshRandomAccess()) {
        if (applicationAccess)
            resumeAfterBroadcast(AIS_NO_ACCESS);
        else
            deferReport(simTime());
        return;
    }
    const auto& eligible = ratdma.getCandidates();
    if (atSlot(eligible.front()) == simTime()) {
        if (eligible.size() == 1 || uniform(0, 1) <= ratdma.getProbability()) {
            pendingSlot = eligible.front();
            auto candidate = classifyCandidate(pendingChannel, pendingSlot, pendingSpan, reporting->getMotion(), true);
            if (applicationAccess)
                transmitBroadcast(candidate);
            else
                transmitReport(candidate.peers);
            return;
        }
        ratdma.rejectFirst();
    }
    scheduleRandomAccess();
}

bool AisMac::refreshRandomAccess(bool reception)
{
    const auto nowSlot = slotAt(simTime());
    const auto own = reporting->getMotion();
    const auto before = ratdma.getCandidates();
    for (const auto slot : before)
        if (atSlot(slot) < simTime() || classifyCandidate(pendingChannel, slot, pendingSpan, own, true).priority < 0)
            ratdma.remove(slot);
    const auto deficit = ratdma.getDeficit();
    if (deficit && (reception || before != ratdma.getCandidates())) {
        std::vector<Candidate> additions;
        for (auto slot = nowSlot + 1; slot <= ratdma.getEnd(); ++slot) {
            const auto& retained = ratdma.getCandidates();
            if (std::binary_search(retained.begin(), retained.end(), slot))
                continue;
            auto candidate = classifyCandidate(pendingChannel, slot, pendingSpan, own, true);
            if (candidate.priority >= 0)
                additions.push_back(std::move(candidate));
        }
        std::stable_sort(additions.begin(), additions.end(), [](const auto& a, const auto& b) {
            return a.priority != b.priority ? a.priority < b.priority : a.priority != 0 && a.distance > b.distance;
        });
        for (size_t i = 0; i < std::min(deficit, additions.size()); ++i)
            ratdma.insert(additions[i].slot);
    }
    if (before != ratdma.getCandidates()) {
        emit(evaluatedFrequencySignal, intval_t(frequencies[pendingChannel]));
        emit(candidateCountSignal, intval_t(ratdma.getCandidates().size()));
        if (mayHaveListeners(candidateSetEvaluatedSignal)) {
            std::map<int64_t, int> priorities;
            for (const auto slot : ratdma.getCandidates())
                priorities.emplace(slot, classifyCandidate(pendingChannel, slot, pendingSpan, own, true).priority);
            CandidateSetObservation observation(SelectionPurpose::RANDOM_ACCESS, frequencies[pendingChannel],
                nowSlot, ratdma.getEnd(), pendingSpan, std::move(priorities), std::nullopt);
            emit(candidateSetEvaluatedSignal, &observation);
        }
    }
    return !ratdma.getCandidates().empty();
}

void AisMac::scheduleRandomAccess()
{
    scheduler->setKind(RANDOM_ACCESS);
    scheduleAt(atSlot(ratdma.getCandidates().front()), scheduler);
}

void AisMac::commitReuse(const std::vector<std::pair<uint32_t, int64_t>>& reusedPeers)
{
    for (const auto& [mmsi, slot] : reusedPeers) {
        const auto expiry = slot + AIS_SLOTS_PER_FRAME;
        const auto entry = reusedUntil.find(mmsi);
        if (entry == reusedUntil.end() || entry->second < expiry)
            reusedUntil.insert_or_assign(mmsi, expiry);
    }
}

void AisMac::scheduleCandidate()
{
    if (candidateIndex == candidates.size()) {
        if (pendingMessage == 18)
            nominalPosition += positionInterval;
        else if (pendingPart == 0)
            nominalStatic += SimTime(360);
        else if (pendingUpdate)
            partBUpdatePending = false;
        else
            partBPending = false;
        schedulePlan(simTime());
        return;
    }
    pendingSlot = candidates[candidateIndex++];
    scheduler->setKind(SENSE);
    scheduleAt(atSlot(pendingSlot) + SimTime(1979, SIMTIME_US), scheduler);
}

bool AisMac::tryTransmit(const Ptr<const AisMessage>& payload, int channel, int span, bool exactRfEnd,
    const CommunicationUpdate *update)
{
    auto frame = encodeAisFrame(payload);
    const auto slot = slotAt(simTime());
    const bool switchingConflict = !isCarrierSense() && profile != SCRIPTED &&
        channel != lastOwnChannel && std::abs(slot - lastOwnSlot) <= 1;
    if (simTime() < busyUntil || switchingConflict || !fitsAisSlots(frame->getChunkLength(), span, isCarrierSense())) {
        emit(frameRejectedSignal, intval_t(payload->getMessageId()));
        return false;
    }
    const auto bits = frame->getChunkLength().get<b>();
    const auto ramp = isCarrierSense() ? 3 : 8;
    const auto rfEnd = simTime() + aisBitTime(ramp) + aisBitTime(bits);
    if (transmissionCoordinator != nullptr && !transmissionCoordinator->admitAis(simTime(), rfEnd)) {
        emit(frameRejectedSignal, intval_t(payload->getMessageId()));
        return false;
    }
    if (update != nullptr) {
        if (update->announcedSlot)
            announcedSlots[channel] = *update->announcedSlot;
        if (update->announcedStatic) {
            announcedStaticSlot = *update->announcedStatic;
            announcedStaticChannel = channel;
        }
        if (update->removedSlot)
            ownSlots[channel].erase(*update->removedSlot);
        if (update->allocation)
            ownSlots[channel].insert_or_assign(update->allocation->first, update->allocation->second);
    }
    auto packet = new Packet("AIS VHF burst", frame);
    packet->addTag<PacketProtocolTag>()->setProtocol(&aisFrameProtocol);
    auto band = packet->addTag<SignalBandReq>();
    band->setCenterFrequency(Hz(frequencies[channel]));
    band->setBandwidth(Hz(25000));
    const auto highPower = profile == CLASS_B_SO ? 5 : isCarrierSense() ? 2 : 12.5;
    packet->addTag<SignalPowerReq>()->setPower(W(lowPower && !isCarrierSense() ? 1 : highPower));
    if (isCarrierSense())
        samplePower(simTime());
    busyUntil = exactRfEnd ? rfEnd : simTime() + aisBitTime(ramp + bits);
    if (transmissionCoordinator == nullptr) {
        for (auto radio : receivers)
            radio->setRadioMode(IRadio::RADIO_MODE_SLEEP);
        scheduleAt(busyUntil, radioRelease);
    }
    lastOwnSlot = slot + span - 1;
    lastOwnChannel = channel;
    Packet report("AIS report", payload);
    report.addTag<PacketProtocolTag>()->setProtocol(&aisProtocol);
    report.addTag<SignalBandInd>()->setCenterFrequency(Hz(frequencies[channel]));
    emit(reportTransmittedSignal, &report);
    send(packet, "radioOut");
    return true;
}

void AisMac::transmitReport(const std::vector<std::pair<uint32_t, int64_t>>& reusedPeers)
{
    const auto now = simTime();
    if (now < quietUntil) {
        schedulePlan(quietUntil);
        return;
    }
    if (isMobile() && !(pendingAssignedSlot && assignedSlotIncrement != 0) &&
        slots.hasShoreReservation(frequencies[pendingChannel], pendingSlot, pendingSpan)) {
        if (isCarrierSense())
            scheduleCandidate();
        else
            schedulePlan(now);
        return;
    }
    if (conflictsWithBroadcastReservation(pendingChannel, pendingSlot, pendingSpan)) {
        schedulePlan(now);
        return;
    }
    Ptr<const AisMessage> payload;
    CommunicationUpdate communicationUpdate;
    std::optional<PositionMigration> migration;
    bool migrationItdma = false;
    const auto id = pendingMessage;
    const auto nextPosition = isCarrierSense() ? nominalPosition + positionInterval : now + positionInterval - aisBitTime(AIS_BITS_PER_SLOT);
    const auto nextSupplemental = id == 1 && changingCourse && positionInterval >= SimTime(6) && positionInterval < SimTime(180) ?
        std::optional<simtime_t>(now + positionInterval / 3) : std::nullopt;
    int64_t reservedSlot = -1;
    if (pendingCommand) {
        payload = pendingCommand;
        pendingCommand = nullptr;
        commands.pop_front();
    }
    else if (id == 20)
        payload = makeShoreReservation(pendingChannel, pendingSlot);
    else {
        const bool position = id == 1 || id == 18;
        bool itdma = position && !isCarrierSense() && !assigned && (now < entryUntil || positionInterval > SimTime(30));
        uint32_t communicationState = id == 3 ? uint32_t(synchronization) << 17 : 0;
        if (position && !pendingRetirement && (positionMigrationRequested || positionMigration)) {
            migration = preparePositionMigration(itdma, communicationState);
            migrationItdma = itdma;
        }
        if (position && !migration && !pendingRetirement && !isCarrierSense() && !assigned && announcedStaticSlot == -1 &&
            nominalStatic >= now && nominalStatic < now + positionInterval && pendingChannel == staticChannel) {
            const auto first = std::max(pendingSlot + 2, slotAt(nominalStatic));
            const auto span = id == 1 ? 2 : 1;
            const auto last = useMigratedReservations ?
                std::min(first + 149, slotAt(getReportPlan(now, nextPosition).positionDue) - span - 1) : first + 149;
            const auto staticSlot = selectSlot(SelectionPurpose::STATIC_ANNOUNCEMENT, pendingChannel, first, last, span,
                nullptr, useMigratedReservations);
            if (staticSlot != -1) {
                communicationUpdate.announcedStatic = staticSlot;
                communicationState = (uint32_t(synchronization) << 17) |
                    ((staticSlot - pendingSlot) << 4) | ((span - 1) << 1);
                itdma = true;
            }
        }
        if (position && !migration && !itdma && !pendingRetirement && !assigned && preferReservedBroadcastAccess && !applicationRequests.empty())
            payload = prepareItdmaBroadcast(id, getReportPlan(now, nextPosition, nextSupplemental).planningTime(), reservedSlot);
        if (!payload) {
            if (pendingRetirement) {
                itdma = false;
                communicationState = uint32_t(synchronization) << 17;
            }
            else if (!migration && communicationState == 0 && (position || id == 4))
                communicationState = makeCommunicationState(pendingSlot, pendingChannel, itdma, communicationUpdate);
            const auto actualId = id == 1 ? (assigned ? 2 : itdma ? 3 : 1) : id;
            payload = reporting->makeReport(actualId, pendingPart, communicationState, itdma, isCarrierSense(), assigned, lowPower, profile == CLASS_A);
        }
    }
    const bool migratedReport = migration || (useMigratedReservations && (id == 1 || id == 18) && !pendingRetirement);
    const auto migrationReuse = migratedReport ?
        classifyCandidate(pendingChannel, pendingSlot, 1, reporting->getMotion(), false).peers :
        std::vector<std::pair<uint32_t, int64_t>>{};
    const auto sent = tryTransmit(payload, pendingChannel, id == 5 ? 2 : 1, false, &communicationUpdate);
    if (sent) {
        commitReuse(reusedPeers);
        commitReuse(migrationReuse);
        if (id == 20 && gate("appIn")->isConnected() && directUtc)
            rememberShoreAdvertisement(*staticPtrCast<const AisDataLinkManagement>(payload), pendingChannel, pendingSlot);
    }
    if (sent && isCarrierSense() && peerAdjustedClock) {
        peerAdjustedClock = false;
        clockAnchor = internalClockAnchor;
    }
    if (pendingRetirement) {
        if (sent) {
            retiringSlots[pendingChannel].erase(pendingSlot);
            ownSlots[pendingChannel].erase(pendingSlot);
        }
        schedulePlan(now);
        return;
    }
    if (id == 1 || id == 18 || id == 4) {
        if (sent)
            sentFirstPosition = true;
        if (assigned && assignmentExpiry == SIMTIME_ZERO && sent)
            assignmentExpiry = now + uniform(240, 480);
        positionChannel = 1 - pendingChannel;
        if (assignedSlotIncrement != 0) {
            firstAssignedSlot = pendingSlot + assignedSlotIncrement;
            if (assignedSlotFrames > 0 && frameSlot(firstAssignedSlot) < frameSlot(pendingSlot) && --assignedSlotFrames == 0)
                assignmentExpiry = now;
        }
        nominalPosition = nextPosition;
        if (sent && migration)
            commitPositionMigration(*migration, migrationItdma);
        if (nextSupplemental) {
            supplementalRemaining = 2;
            supplementalPosition = *nextSupplemental;
        }
    }
    else if (id == 3) {
        positionChannel = 1 - pendingChannel;
        --supplementalRemaining;
        supplementalPosition += positionInterval / 3;
    }
    else if (id == 20) {
        nextReservation = now + SimTime(15);
        staticChannel = 1 - pendingChannel;
    }
    else if (id == 5)
        nominalStatic = now + SimTime(360);
    else if (id == 24 && profile == CLASS_A)
        nominalManufacturer = now + SimTime(86400);
    else if (id == 24 && pendingUpdate)
        partBUpdatePending = false;
    else if (id == 24 && pendingPart == 0) {
        partBPending = sent;
        partBDue = now + SimTime(5);
        partBDeadline = now + SimTime(60);
        nominalStatic = now + SimTime(360);
    }
    else if (id == 24) {
        partBPending = false;
        if (sent)
            staticChannel = 1 - pendingChannel;
    }
    if (sent && reservedSlot >= 0) {
        ownSlots[pendingChannel].erase(pendingSlot);
        const auto& request = applicationRequests.front();
        broadcastReservation = BroadcastReservation{
            frequencies[pendingChannel], reservedSlot, request.span, applicationSocket, request.id
        };
        applicationAccess = BROADCAST_ITDMA;
        pendingSlot = reservedSlot;
        pendingSpan = request.span;
        scheduler->setKind(RESERVED_BROADCAST);
        scheduleAt(atSlot(reservedSlot), scheduler);
    }
    else
        schedulePlan(now);
}

void AisMac::handleMessageWhenUp(cMessage *message)
{
    if (message == scheduler) {
        switch (message->getKind()) {
            case PLAN: scheduleReport(); break;
            case RANDOM_ACCESS: attemptRandomAccess(); break;
            case SENSE: {
                samplePower(simTime());
                const auto start = atSlot(pendingSlot) + SimTime(833, SIMTIME_US);
                const auto measured = computePower(pendingChannel, start, simTime())->computeMaxPower(start, simTime()).get();
                const auto& samples = noiseSamples[pendingChannel];
                const auto threshold = samples.empty() ? 0.0 : std::clamp(samples.front().power.get() * 10, std::pow(10.0, -13.7), std::pow(10.0, -10.7));
                if (samples.empty() || measured > threshold || !isFree(pendingChannel, pendingSlot, 1)) {
                    emit(carrierBusySignal, intval_t(pendingChannel));
                    scheduleCandidate();
                }
                else {
                    scheduler->setKind(TRANSMIT);
                    scheduleAt(atSlot(pendingSlot) + aisBitTime(20), scheduler);
                }
                break;
            }
            case TRANSMIT: transmitReport(); break;
            case RESERVED_BROADCAST:
                reconsiderApplicationAccess();
                if (applicationAccess)
                    transmitBroadcast({pendingSlot});
                break;
        }
    }
    else if (message == radioRelease) {
        for (auto radio : receivers)
            radio->setRadioMode(IRadio::RADIO_MODE_RECEIVER);
        lastPowerSample = simTime();
    }
    else if (message == sensing) {
        if (isCarrierSense()) {
            samplePower(simTime());
            if (!regions.empty())
                updateRegion();
        }
        else {
            const auto priorInterval = positionInterval;
            const bool wasChangingCourse = changingCourse;
            updateTiming();
            updateRegion();
            reconsiderApplicationAccess();
            const bool newSupplementalReport = !wasChangingCourse && changingCourse &&
                supplementalRemaining > 0 && supplementalPosition == simTime();
            if ((priorInterval != positionInterval || newSupplementalReport) &&
                scheduler->isScheduled() && scheduler->getKind() == PLAN) {
                cancelEvent(scheduler);
                schedulePlan(simTime());
            }
        }
        scheduleAt(simTime() + (isCarrierSense() ? aisBitTime(AIS_BITS_PER_SLOT) : SimTime(1)), sensing);
    }
    else if (message->arrivedOn("scriptedIn")) {
        auto packet = check_and_cast<Packet *>(message);
        if (const auto payload = decodeAisPayload(*packet))
            tryTransmit(payload, packet->getKind() == 1 ? 1 : 0, payload->getMessageId() == 5 ? 2 : 1);
        delete packet;
    }
    else if (message->arrivedOn("appIn"))
        handleApplicationRequest(check_and_cast<AisServiceRequest *>(message));
    else
        receiveFrame(check_and_cast<Packet *>(message));
}

void AisMac::receiveSignal(cComponent *source, simsignal_t signal, intval_t value, cObject *details)
{
    Enter_Method_Silent();
    if (!scheduler->isScheduled())
        return;
    if (profile == CLASS_A)
        nominalStatic = simTime();
    else if (value == 2)
        partBUpdatePending = true;
    else
        return;
    reconsiderApplicationAccess();
    if (scheduler->getKind() == PLAN) {
        cancelEvent(scheduler);
        schedulePlan(simTime());
    }
}

void AisMac::receiveSignal(cComponent *source, simsignal_t signal, cObject *value, cObject *details)
{
    Enter_Method_Silent();
    if (!regions.empty() && sensing->isScheduled() && sensing->getArrivalTime() > simTime())
        rescheduleAt(simTime(), sensing);
}

void AisMac::indicate(int socketId, AisServiceOperation operation, AisServiceResult result, uint64_t requestId)
{
    auto indication = new AisServiceIndication("AIS service outcome");
    indication->addTag<SocketInd>()->setSocketId(socketId);
    indication->addTag<PacketProtocolTag>()->setProtocol(&aisProtocol);
    indication->setOperation(operation);
    indication->setResult(result);
    indication->setRequestId(requestId);
    send(indication, "appOut");
}

void AisMac::handleApplicationRequest(AisServiceRequest *request)
{
    const std::unique_ptr<AisServiceRequest> owned(request);
    const auto socketId = request->getTag<SocketReq>()->getSocketId();
    const auto operation = request->getOperation();
    if (operation == AIS_BIND) {
        if (applicationSocket)
            indicate(socketId, operation, AIS_ALREADY_BOUND);
        else {
            applicationSocket = socketId;
            indicate(socketId, operation, AIS_SUCCESS);
        }
    }
    else if (applicationSocket == socketId) {
        if (operation == AIS_CLOSE) {
            if (applicationAccess) {
                if (applicationAccess == BROADCAST_ITDMA)
                    broadcastReservation->socket.reset();
                applicationAccess = NO_BROADCAST;
                cancelEvent(scheduler);
                schedulePlan(getReportPlan(simTime()).planningTime());
            }
            applicationRequests.clear();
            applicationSocket.reset();
            indicate(socketId, operation, AIS_SUCCESS);
        }
        else if (operation == AIS_BROADCAST)
            submitBroadcast(*request);
    }
}

AisServiceResult AisMac::checkBroadcastAccess() const
{
    if (!directUtc || (profile != CLASS_A && profile != CLASS_B_SO && profile != SHORE))
        return AIS_UNSUPPORTED;
    const auto now = simTime();
    if (now < readyTime || now < quietUntil || (isMobile() && (!sentFirstPosition || now < entryUntil)))
        return AIS_NOT_READY;
    return AIS_SUCCESS;
}

void AisMac::submitBroadcast(const AisServiceRequest& request)
{
    if (!applicationAccess)
        expireApplicationRequests();
    const auto id = request.getRequestId();
    auto result = checkBroadcastAccess();
    const auto count = request.getApplicationDataArraySize();
    if (result == AIS_SUCCESS && (count > 119 || request.getDac() > 999 || request.getFi() > 63))
        result = AIS_INVALID_DATA;
    if (result != AIS_SUCCESS) {
        indicate(*applicationSocket, AIS_BROADCAST, result, id);
        return;
    }

    auto payload = makeShared<AisBinaryBroadcast>();
    payload->setMmsi(reporting->par("mmsi").intValue());
    payload->setDac(request.getDac());
    payload->setFi(request.getFi());
    payload->setChunkLength(b(56 + 8 * count));
    payload->setApplicationDataArraySize(count);
    for (size_t i = 0; i < count; ++i)
        payload->setApplicationData(i, request.getApplicationData(i));
    const auto length = encodeAisFrame(payload)->getChunkLength();
    const auto limit = profile == SHORE && preferReservedBroadcastAccess ? 5 : 3;
    int span = 1;
    while (span <= limit && !fitsAisSlots(length, span, false))
        ++span;
    if (span > limit) {
        indicate(*applicationSocket, AIS_BROADCAST, AIS_FRAME_TOO_LONG, id);
        return;
    }
    const auto now = simTime();
    const auto duration = aisBitTime(8) + aisBitTime(length.get<b>());
    if (span == 1 && !preferReservedBroadcastAccess && !hasBroadcastAllowance(slotAt(now) + 1, 1) &&
        !hasBroadcastAllowance(slotAt(now + SimTime(4) - duration), 1)) {
        indicate(*applicationSocket, AIS_BROADCAST, AIS_ALLOWANCE_EXHAUSTED, id);
        return;
    }
    applicationRequests.push_back({id, now, payload, length, span});
    if (scheduler->isScheduled() && scheduler->getKind() == PLAN && scheduler->getArrivalTime() > now)
        rescheduleAt(now, scheduler);
}

void AisMac::expireApplicationRequests()
{
    while (!applicationRequests.empty() && applicationRequests.front().due + SimTime(4) <= simTime())
        finishBroadcast(AIS_EXPIRED);
}

bool AisMac::hasBroadcastAllowance(int64_t slot, int span) const
{
    if (!isMobile())
        return true;
    const auto frame = slot - frameSlot(slot);
    return frameSlot(slot) + span <= AIS_SLOTS_PER_FRAME &&
        (frame != allowanceFrame || allowanceUsed + span <= 20);
}

bool AisMac::conflictsWithBroadcastReservation(int channel, int64_t slot, int span) const
{
    if (!broadcastReservation)
        return false;
    const auto& reservation = *broadcastReservation;
    const auto end = reservation.slot + reservation.span;
    if (atSlot(end) <= simTime())
        return false;
    if (reservation.frequency == frequencies[channel])
        return slot < end && reservation.slot < slot + span;
    return reservation.frequency == frequencies[1 - channel] &&
        slot <= end && reservation.slot <= slot + span;
}

bool AisMac::ownsBroadcastReservation(int channel, int64_t slot, int span) const
{
    return broadcastReservation && applicationSocket && broadcastReservation->socket == applicationSocket &&
        !applicationRequests.empty() && broadcastReservation->requestId == applicationRequests.front().id &&
        broadcastReservation->frequency == frequencies[channel] && broadcastReservation->slot == slot &&
        broadcastReservation->span == span;
}

bool AisMac::hasOwnReservation(int channel, int64_t slot, int span, bool useOwnBroadcast) const
{
    if (!useOwnBroadcast && conflictsWithBroadcastReservation(channel, slot, span))
        return true;
    for (int band = 0; band < 2; ++band) {
        const auto first = band == channel ? slot : slot - 1;
        const auto last = band == channel ? slot + span - 1 : slot + span;
        const auto between = [first, last](int64_t reserved) { return first <= reserved && reserved <= last; };
        const auto own = ownSlots[band].lower_bound(first);
        const auto retiring = retiringSlots[band].lower_bound(first);
        if ((own != ownSlots[band].end() && own->first <= last) ||
            (retiring != retiringSlots[band].end() && *retiring <= last) || between(announcedSlots[band]))
            return true;
        if (positionMigration && between(positionMigration->next[band].slot))
            return true;
        if (announcedStaticSlot >= 0 && announcedStaticChannel == band &&
            (between(announcedStaticSlot) || (profile == CLASS_A && between(announcedStaticSlot + 1))))
            return true;
        if (assigned && assignedSlotIncrement > 0 && positionChannel == band && firstAssignedSlot >= 0) {
            const auto displacement = std::max(int64_t(0), first - firstAssignedSlot);
            const auto increment = int64_t(assignedSlotIncrement);
            const auto next = firstAssignedSlot + ((displacement + increment - 1) / increment) * increment;
            if (next <= last)
                return true;
        }
    }
    return false;
}

bool AisMac::hasEquipmentCommitment(simtime_t start, simtime_t end) const
{
    if (!isUp() || start >= end)
        return false;
    if (simTime() < busyUntil && simTime() < end && start < busyUntil)
        return true;
    if (scheduler->isScheduled() && scheduler->getKind() != PLAN) {
        const auto first = scheduler->getArrivalTime();
        if (first < end && start < atSlot(pendingSlot + pendingSpan))
            return true;
    }

    const auto first = slotAt(start);
    const auto last = slotAt(end - SimTime::fromRaw(1));
    const auto between = [first, last](int64_t slot) { return first <= slot && slot <= last; };
    if (broadcastReservation && first < broadcastReservation->slot + broadcastReservation->span && broadcastReservation->slot <= last)
        return true;
    if (announcedStaticSlot >= 0 && first < announcedStaticSlot + (profile == CLASS_A ? 2 : 1) && announcedStaticSlot <= last)
        return true;
    for (int band = 0; band < 2; band++) {
        const auto own = ownSlots[band].lower_bound(first);
        const auto retiring = retiringSlots[band].lower_bound(first);
        if ((own != ownSlots[band].end() && own->first <= last) ||
            (retiring != retiringSlots[band].end() && *retiring <= last) || between(announcedSlots[band]) ||
            (positionMigration && between(positionMigration->next[band].slot)))
            return true;
    }
    if (assigned && assignedSlotIncrement > 0 && firstAssignedSlot >= 0) {
        const auto displacement = std::max(int64_t(0), first - firstAssignedSlot);
        const auto increment = int64_t(assignedSlotIncrement);
        return between(firstAssignedSlot + ((displacement + increment - 1) / increment) * increment);
    }
    return false;
}

bool AisMac::hasNearbyEquipmentBase(uint32_t mmsi) const
{
    const auto peer = peers.find(mmsi);
    if (peer == peers.end() || !peer->second.base || reporting == nullptr)
        return false;
    const auto own = reporting->getMotion();
    return distanceNm(own.longitude, own.latitude, peer->second.baseLongitude, peer->second.baseLatitude) <= 120;
}

AisMac::EquipmentSlotState AisMac::getEquipmentSlotState(int channel, simtime_t start, simtime_t end) const
{
    const auto own = reporting == nullptr ? AisReporting::Motion{} : reporting->getMotion();
    const auto frequency = frequencies.at(channel);
    auto state = EquipmentSlotState::FREE;
    const auto first = slotAt(start);
    const auto last = slotAt(end - SimTime::fromRaw(1));
    const auto distance = [&](uint32_t mmsi) {
        const auto peer = peers.find(mmsi);
        return peer == peers.end() ? INFINITY :
            distanceNm(own.longitude, own.latitude, peer->second.longitude, peer->second.latitude);
    };

    for (auto slot = first; slot <= last; slot++) {
        if (baseTimeoutZeroTargets.count({frequency, slot}))
            return EquipmentSlotState::UNAVAILABLE;
        if (const auto allocations = slots.find(frequency, slot)) {
            for (const auto& allocation : *allocations) {
                const auto range = distance(allocation.mmsi);
                const auto reused = reusedUntil.find(allocation.mmsi);
                // M.2092-2 A3-4.3.6 and M.1371-5 A2-4.4.1.
                if (allocation.timeoutZeroTarget || !std::isfinite(range) ||
                    (allocation.shore && range <= 120) || (reused != reusedUntil.end() && reused->second > slot))
                    return EquipmentSlotState::UNAVAILABLE;
                state = EquipmentSlotState::AVAILABLE;
            }
        }
        for (const auto& block : observedEquipmentBlocks) {
            if (block.frequency != frequency || slot < block.first || slot >= block.expiry + block.span - 1)
                continue;
            const auto displacement = slot - block.first;
            const auto blockStart = slot - displacement % block.step;
            if (blockStart < block.expiry && slot - blockStart < block.span) {
                const auto range = distance(block.mmsi);
                if (!std::isfinite(range) || range <= 120)
                    return EquipmentSlotState::UNAVAILABLE;
                state = EquipmentSlotState::AVAILABLE;
            }
        }
    }
    return state;
}

bool AisMac::AdvertisedBlock::startsAt(int64_t slot) const
{
    return start <= slot && slot <= last - (span - 1) && (slot - start) % period == 0;
}

bool AisMac::AdvertisedBlock::overlaps(int64_t first, int64_t end, std::optional<int64_t> exempt) const
{
    const auto offset = std::max(int64_t(0), first - (span - 1) - start);
    auto occurrence = start + (offset + period - 1) / period * period;
    if (exempt == occurrence)
        occurrence += period;
    return occurrence < end && occurrence <= last - (span - 1);
}

bool AisMac::hasShoreReservation(int channel, int64_t slot, int span) const
{
    for (const auto& block : advertisedBlocks) {
        if (block.frequency == frequencies[channel] && block.overlaps(slot, slot + span))
            return true;
        if (span > 1 && block.frequency == frequencies[1 - channel] && block.overlaps(slot - 1, slot + span + 1))
            return true;
    }
    for (const auto& block : shoreReservations[channel]) {
        const auto period = block.increment == 0 ? AIS_SLOTS_PER_FRAME : int(block.increment);
        for (auto current = slot; current < slot + span; ++current)
            for (unsigned int i = 0; i < block.slotCount; ++i)
                if (frameSlot(current - i) % period == int(block.offset) % period)
                    return true;
    }
    return false;
}

bool AisMac::isApplicationCandidate(int channel, int64_t slot, simtime_t boundary) const
{
    const auto& request = applicationRequests.front();
    const auto end = atSlot(slot) + request.duration();
    return end <= std::min(request.due + SimTime(4), boundary) &&
        hasBroadcastAllowance(slot, request.span) && !hasOwnReservation(channel, slot, request.span) &&
        (profile != SHORE || !hasShoreReservation(channel, slot, request.span));
}

bool AisMac::isReservedBroadcastCandidate(int channel, int64_t slot, simtime_t boundary) const
{
    const auto& request = applicationRequests.front();
    const auto start = atSlot(slot);
    return start >= simTime() && start >= busyUntil &&
        start + request.duration() <= std::min(request.due + SimTime(4), boundary) &&
        (channel == lastOwnChannel || std::abs(slot - lastOwnSlot) > 1) &&
        !hasOwnReservation(channel, slot, request.span, ownsBroadcastReservation(channel, slot, request.span));
}

bool AisMac::isFatdmaCandidate(int channel, int64_t slot, simtime_t boundary) const
{
    if (!isReservedBroadcastCandidate(channel, slot, boundary))
        return false;
    const auto frequency = frequencies[channel];
    const auto span = applicationRequests.front().span;
    if (!isFree(channel, slot, span))
        return false;
    for (const auto& block : advertisedBlocks) {
        if (!block.eligibleForFatdma || block.frequency != frequency || block.span < span || !block.startsAt(slot))
            continue;
        const bool overlap = std::any_of(advertisedBlocks.begin(), advertisedBlocks.end(), [&](const auto& other) {
            if (other.frequency == frequency) {
                const auto exempt = other.configured && other.span == block.span ? std::optional<int64_t>(slot) : std::nullopt;
                return other.overlaps(slot, slot + span, exempt);
            }
            return other.frequency == frequencies[1 - channel] && other.overlaps(slot - 1, slot + span + 1);
        });
        if (!overlap)
            return true;
    }
    return false;
}

bool AisMac::tryPlanFatdma(int channel, simtime_t boundary)
{
    const auto& request = applicationRequests.front();
    const auto last = slotAt(std::min(boundary, request.due + SimTime(4)) - request.duration());
    for (auto slot = slotAt(simTime()) + 1; slot <= last; ++slot) {
        if (isFatdmaCandidate(channel, slot, boundary)) {
            applicationAccess = BROADCAST_FATDMA;
            pendingSlot = slot;
            pendingChannel = channel;
            pendingSpan = request.span;
            scheduler->setKind(RESERVED_BROADCAST);
            scheduleAt(atSlot(slot), scheduler);
            return true;
        }
    }
    return false;
}

Ptr<const AisMessage> AisMac::prepareItdmaBroadcast(int message, simtime_t boundary, int64_t& reservedSlot)
{
    auto& request = applicationRequests.front();
    const auto& allocations = ownSlots[pendingChannel];
    const auto carrier = allocations.find(pendingSlot);
    if (request.ratdmaOnly || !applicationSocket || checkBroadcastAccess() != AIS_SUCCESS ||
        pendingChannel != getBroadcastChannel() || carrier == allocations.end() || carrier->second.countdown != 0)
        return nullptr;
    if (broadcastReservation && atSlot(broadcastReservation->slot + broadcastReservation->span) > simTime())
        return nullptr;
    broadcastReservation.reset();
    request.ratdmaOnly = true;
    const auto last = slotAt(std::min(boundary, request.due + SimTime(4)) - request.duration());
    const auto motion = reporting->getMotion();
    std::vector<int64_t> eligible;
    for (auto slot = pendingSlot + 1; slot <= last; ++slot)
        if (isReservedBroadcastCandidate(pendingChannel, slot, boundary) &&
            classifyCandidate(pendingChannel, slot, request.span, motion, false).priority == 0)
            eligible.push_back(slot);
    if (eligible.empty())
        return nullptr;
    const auto chosen = eligible[intuniform(0, eligible.size() - 1)];
    const auto communicationState = (uint32_t(synchronization) << 17) |
        (uint32_t(chosen - pendingSlot) << 4) | (uint32_t(request.span - 1) << 1);
    const auto payload = reporting->makeReport(message == 1 ? 3 : message, pendingPart,
        communicationState, true, false, false, lowPower, profile == CLASS_A);
    if (!fitsAisSlots(encodeAisFrame(payload)->getChunkLength(), 1, false))
        return nullptr;
    reservedSlot = chosen;
    return payload;
}

bool AisMac::tryPlanApplication(simtime_t boundary)
{
    const auto now = simTime();
    if (boundary <= now)
        return false;
    advertisedBlocks.erase(std::remove_if(advertisedBlocks.begin(), advertisedBlocks.end(), [&](const auto& block) {
        return atSlot(block.last + 1) <= now;
    }), advertisedBlocks.end());
    while (!applicationRequests.empty()) {
        const auto result = checkBroadcastAccess();
        if (result != AIS_SUCCESS) {
            finishBroadcast(result);
            continue;
        }
        const auto& request = applicationRequests.front();
        const auto channel = getBroadcastChannel();
        if (profile == SHORE && preferReservedBroadcastAccess && !request.ratdmaOnly && tryPlanFatdma(channel, boundary))
            return true;
        if (request.span > 3) {
            finishBroadcast(AIS_NO_ACCESS);
            continue;
        }
        const auto first = std::max(slotAt(now), slotAt(request.due)) + 1;
        const auto last = std::min(slotAt(request.due) + 150 - (request.span - 1),
            slotAt(std::min(boundary, request.due + SimTime(4)) - request.duration()));
        pendingChannel = channel;
        pendingSpan = request.span;
        applicationAccess = BROADCAST_RATDMA;
        applicationBoundary = boundary;
        std::vector<int64_t> eligible;
        selectSlot(SelectionPurpose::RANDOM_ACCESS, pendingChannel, first, last, pendingSpan, &eligible);
        if (eligible.size() >= 4) {
            ratdma.start(std::move(eligible), last);
            scheduleRandomAccess();
            return true;
        }
        bool fitsFrame = false;
        bool hasAllowance = false;
        for (auto start = first; isMobile() && start <= last; start += AIS_SLOTS_PER_FRAME - frameSlot(start)) {
            fitsFrame |= frameSlot(start) + request.span <= AIS_SLOTS_PER_FRAME;
            hasAllowance |= hasBroadcastAllowance(start, request.span);
        }
        finishBroadcast(fitsFrame && !hasAllowance ? AIS_ALLOWANCE_EXHAUSTED : AIS_NO_ACCESS);
    }
    schedulePlan(boundary);
    return true;
}

void AisMac::finishBroadcast(AisServiceResult result)
{
    const auto id = applicationRequests.front().id;
    applicationRequests.pop_front();
    if (applicationAccess == BROADCAST_ITDMA)
        broadcastReservation->socket.reset();
    applicationAccess = NO_BROADCAST;
    if (applicationSocket)
        indicate(*applicationSocket, AIS_BROADCAST, result, id);
}

void AisMac::resumeAfterBroadcast(AisServiceResult result)
{
    finishBroadcast(result);
    schedulePlan(applicationRequests.empty() ? getReportPlan(simTime()).planningTime() : simTime());
}

void AisMac::reconsiderApplicationAccess()
{
    if (!applicationAccess)
        return;
    const auto access = checkBroadcastAccess();
    const auto now = simTime();
    const auto boundary = getReportPlan(now).planningTime();
    const auto channel = getBroadcastChannel();
    if (applicationAccess == BROADCAST_FATDMA) {
        if (access != AIS_SUCCESS || channel != pendingChannel || !isFatdmaCandidate(channel, pendingSlot, boundary)) {
            cancelEvent(scheduler);
            auto& request = applicationRequests.front();
            if (access == AIS_SUCCESS && request.span <= 3) {
                request.ratdmaOnly = true;
                applicationAccess = NO_BROADCAST;
                schedulePlan(now);
            }
            else
                resumeAfterBroadcast(access == AIS_SUCCESS ? AIS_NO_ACCESS : access);
        }
        return;
    }
    if (applicationAccess == BROADCAST_ITDMA) {
        AisServiceResult result = access;
        if (result == AIS_SUCCESS) {
            if (!ownsBroadcastReservation(channel, pendingSlot, pendingSpan) ||
                atSlot(pendingSlot) + applicationRequests.front().duration() > boundary)
                result = AIS_INTERRUPTED;
            else if (!isReservedBroadcastCandidate(channel, pendingSlot, boundary) ||
                     classifyCandidate(channel, pendingSlot, pendingSpan, reporting->getMotion(), false, true).priority != 0)
                result = AIS_NO_ACCESS;
        }
        if (result != AIS_SUCCESS) {
            cancelEvent(scheduler);
            resumeAfterBroadcast(result);
        }
        return;
    }
    const auto& candidates = ratdma.getCandidates();
    if (access != AIS_SUCCESS || channel != pendingChannel ||
        (boundary < applicationBoundary && !isApplicationCandidate(channel, candidates.back(), boundary))) {
        cancelEvent(scheduler);
        resumeAfterBroadcast(access == AIS_SUCCESS ? AIS_INTERRUPTED : access);
    }
}

void AisMac::transmitBroadcast(const Candidate& candidate)
{
    const bool random = applicationAccess == BROADCAST_RATDMA;
    if (!tryTransmit(applicationRequests.front().payload, pendingChannel, pendingSpan, !random || pendingSpan > 1)) {
        resumeAfterBroadcast(AIS_NO_ACCESS);
        return;
    }
    if (random) {
        commitReuse(candidate.peers);
        if (txMode == 0)
            broadcastChannel = 1 - pendingChannel;
        if (isMobile()) {
            const auto frame = candidate.slot - frameSlot(candidate.slot);
            if (frame != allowanceFrame) {
                allowanceFrame = frame;
                allowanceUsed = 0;
            }
            allowanceUsed += pendingSpan;
        }
    }
    resumeAfterBroadcast(AIS_SUCCESS);
}

void AisMac::rememberShoreAdvertisement(const AisDataLinkManagement& advertisement, int channel, int64_t slot)
{
    advertisedBlocks.erase(std::remove_if(advertisedBlocks.begin(), advertisedBlocks.end(), [&](const auto& block) {
        return block.last < slot;
    }), advertisedBlocks.end());
    for (size_t i = 0; i < advertisement.getReservationsArraySize(); ++i) {
        const auto& entry = advertisement.getReservations(i);
        const auto start = slot + entry.offset;
        const auto period = entry.increment == 0 ? AIS_SLOTS_PER_FRAME : int(entry.increment);
        const auto end = slot + entry.timeoutMinutes * AIS_SLOTS_PER_FRAME;
        if (start < end && entry.slotCount != 0) {
            const auto last = start + (end - 1 - start) / period * period + entry.slotCount - 1;
            const bool configured = i >= 2;
            advertisedBlocks.push_back({frequencies[channel], start, last, period, int(entry.slotCount), configured,
                configured && sentFirstPosition});
        }
    }
}

void AisMac::receiveFrame(Packet *packet)
{
    const auto channel = packet->getArrivalGate()->getIndex();
    const auto timing = packet->getTag<SignalTimeInd>();
    const auto physicalBand = packet->findTag<SignalBandInd>();
    auto message = decodeAisFrame(*packet);
    if (!message) {
        emit(frameRejectedSignal, intval_t(0));
        delete packet;
        return;
    }
    if (profile != SCRIPTED)
        observe(message, channel, timing->getStartTime());
    auto report = new Packet("AIS report", message);
    report->addTag<PacketProtocolTag>()->setProtocol(&aisProtocol);
    auto reportBand = report->addTag<SignalBandInd>();
    if (physicalBand && std::isfinite(physicalBand->getCenterFrequency().get()) && physicalBand->getCenterFrequency().get() > 0 &&
        std::isfinite(physicalBand->getBandwidth().get()) && physicalBand->getBandwidth().get() > 0) {
        reportBand->setCenterFrequency(physicalBand->getCenterFrequency());
        reportBand->setBandwidth(physicalBand->getBandwidth());
    }
    else
        reportBand->setCenterFrequency(Hz(frequencies[channel]));
    report->addTag<SignalTimeInd>()->setStartTime(timing->getStartTime());
    report->getTagForUpdate<SignalTimeInd>()->setEndTime(timing->getEndTime());
    if (message->getMessageId() == 8 && profile != SCRIPTED) {
        const auto limit = isCarrierSense() ? 1 : 5;
        // Message 8 has no allocation field. Count only the span needed by this received burst.
        int span = 1;
        while (span <= limit && !fitsAisSlots(packet->getDataLength(), span, false))
            ++span;
        if (span <= limit) {
            if (!isCarrierSense())
                slots.reserve(frequencies[channel], slotAt(timing->getStartTime() + aisBitTime(3)), span,
                              message->getMmsi(), peers.at(message->getMmsi()).base);
            if (applicationSocket && (!isCarrierSense() || par("receiveBinaryBroadcasts").boolValue())) {
                auto delivery = report->dup();
                delivery->addTag<SocketInd>()->setSocketId(*applicationSocket);
                send(delivery, "appOut");
            }
        }
    }
    const auto id = message->getMessageId();
    const bool affectsAllocations = id <= 4 || id == 8 || id == 18 || id == 20;
    if (affectsAllocations && scheduler->isScheduled() && scheduler->getKind() == RANDOM_ACCESS) {
        if (!refreshRandomAccess(true)) {
            cancelEvent(scheduler);
            if (applicationAccess)
                resumeAfterBroadcast(AIS_NO_ACCESS);
            else
                deferReport(simTime());
        }
        else if (scheduler->getArrivalTime() != atSlot(ratdma.getCandidates().front())) {
            cancelEvent(scheduler);
            scheduleRandomAccess();
        }
    }
    else if (affectsAllocations && scheduler->isScheduled() && scheduler->getKind() == RESERVED_BROADCAST)
        reconsiderApplicationAccess();
    send(report, "reportOut");
    delete packet;
}

void AisMac::observe(const Ptr<const AisMessage>& message, int channel, simtime_t arrival)
{
    const auto now = simTime();
    const int64_t slot = slotAt(arrival + aisBitTime(3));
    const auto frequency = frequencies[channel];
    auto& peer = peers[message->getMmsi()];
    peer.frequency = frequency;
    peer.lastHeard = now;
    uint32_t state = 0;
    bool itdma = false;
    bool position = true;
    if (const auto report = dynamicPtrCast<const AisClassAPositionReport>(message)) {
        peer.longitude = report->getLongitude();
        peer.latitude = report->getLatitude();
        state = report->getCommunicationState();
        itdma = report->getMessageId() == 3;
    }
    else if (const auto report = dynamicPtrCast<const AisBaseStationReport>(message)) {
        peer.longitude = report->getLongitude();
        peer.latitude = report->getLatitude();
        peer.baseLongitude = peer.longitude;
        peer.baseLatitude = peer.latitude;
        state = report->getCommunicationState();
        peer.base = true;
        if (transmissionCoordinator != nullptr)
            emit(baseStationObservedSignal, intval_t(message->getMmsi()));
    }
    else if (const auto report = dynamicPtrCast<const AisClassBPositionReport>(message)) {
        peer.longitude = report->getLongitude();
        peer.latitude = report->getLatitude();
        state = report->getCommunicationState();
        itdma = report->getItdma();
        peer.classB = true;
        peer.carrierSense = report->getCarrierSense();
    }
    else
        position = false;

    if (position) {
        peer.previous = peer.last;
        peer.last = now;
        peer.synchronization = state >> 17;
        const auto timeout = (state >> 14) & 7;
        const auto submessage = state & 0x3FFF;
        if (!itdma && timeout >= 3 && timeout % 2)
            peer.heardCount = submessage;
        if (message->getRepeatIndicator() == 0)
            updateSynchronization(peer, message->getMmsi(), itdma ? 0 : timeout, submessage, arrival);
        const auto adjustedSlot = slotAt(arrival + aisBitTime(3));
        slots.reserve(frequency, adjustedSlot, 1, message->getMmsi(), peer.base);
        if (peer.carrierSense)
            return;
        if (itdma) {
            const auto code = (state >> 1) & 7;
            const auto offset = ((state >> 4) & 0x1FFF) + (code >= 5 ? 8192 : 0);
            const auto length = code >= 5 ? code - 4 : code + 1;
            if (offset != 0) {
                slots.reserve(frequency, adjustedSlot + offset, length, message->getMmsi(), false);
                if (state & 1)
                    slots.reserve(frequency, adjustedSlot + offset + AIS_SLOTS_PER_FRAME, length, message->getMmsi(), false, length == 1);
            }
        }
        else if (!peer.base)
            slots.updateSotdma(frequency, adjustedSlot, message->getMmsi(), timeout, submessage);
        else if (transmissionCoordinator != nullptr && timeout == 0 && submessage != 0)
            baseTimeoutZeroTargets.emplace(frequency, adjustedSlot + submessage);
    }
    else if (const auto report = dynamicPtrCast<const AisDataLinkManagement>(message)) {
        if (transmissionCoordinator != nullptr) {
            for (size_t i = 0; i < report->getReservationsArraySize(); i++) {
                const auto& reservation = report->getReservations(i);
                const auto first = slot + reservation.offset;
                const auto limit = slot + reservation.timeoutMinutes * AIS_SLOTS_PER_FRAME;
                const int step = reservation.increment == 0 ? AIS_SLOTS_PER_FRAME : reservation.increment;
                if (reservation.slotCount == 0 || reservation.slotCount > 5 || first >= limit)
                    continue;
                observedEquipmentBlocks.erase(std::remove_if(observedEquipmentBlocks.begin(), observedEquipmentBlocks.end(),
                    [&](const auto& block) {
                        return block.expiry <= slot || (block.mmsi == message->getMmsi() &&
                            block.frequency == frequency && block.step == step && (first - block.first) % step == 0);
                    }), observedEquipmentBlocks.end());
                observedEquipmentBlocks.push_back({message->getMmsi(), frequency, first, limit, step, static_cast<int>(reservation.slotCount)});
            }
        }
        const auto own = reporting->getMotion();
        if (isMobile() && (isCarrierSense() || (peer.base &&
                distanceNm(own.longitude, own.latitude, peer.longitude, peer.latitude) <= 120))) {
            for (size_t i = 0; i < report->getReservationsArraySize(); ++i) {
                const auto& reservation = report->getReservations(i);
                if (reservation.slotCount == 0 || reservation.slotCount > 5)
                    continue;
                const auto step = reservation.increment == 0 ? AIS_SLOTS_PER_FRAME : reservation.increment;
                const auto limit = slot + reservation.timeoutMinutes * AIS_SLOTS_PER_FRAME;
                for (auto block = slot + reservation.offset; block < limit; block += step)
                    slots.reserve(frequency, block, reservation.slotCount, message->getMmsi(), true);
            }
        }
    }
    else if (isMobile()) {
        if (const auto assignment = dynamicPtrCast<const AisAssignment>(message)) {
            if (!isCarrierSense())
                applyAssignment(*assignment, channel, slot);
        }
        else if (const auto report = dynamicPtrCast<const AisGroupAssignment>(message)) {
            const auto own = reporting->getMotion();
            if (peer.base && distanceNm(own.longitude, own.latitude, peer.longitude, peer.latitude) <= 120)
                applyGroupAssignment(*report);
        }
        else if (const auto report = dynamicPtrCast<const AisRegionalChannelManagement>(message)) {
            const auto own = reporting->getMotion();
            if (report->getMode() == 0 && (isCarrierSense() ||
                    (peer.base && distanceNm(own.longitude, own.latitude, peer.longitude, peer.latitude) <= 120)))
                rememberRegion(report->getSouthWestLongitude(), report->getSouthWestLatitude(),
                    report->getNorthEastLongitude(), report->getNorthEastLatitude(),
                    report->getChannelA(), report->getChannelB(), report->getLowPower());
        }
        else if (const auto report = dynamicPtrCast<const AisAddressedChannelManagement>(message)) {
            const auto mmsi = reporting->par("mmsi").intValue();
            if (report->getMode() == 0 && (report->getDestination1() == mmsi || report->getDestination2() == mmsi)) {
                const auto own = reporting->getMotion();
                if (const auto region = findRegion(own.longitude, own.latitude))
                    rememberRegion(region->west, region->south, region->east, region->north,
                        report->getChannelA(), report->getChannelB(), report->getLowPower());
            }
        }
    }
}

void AisMac::updateSynchronization(const Peer& peer, uint32_t mmsi, int timeout, int submessage, simtime_t arrival)
{
    if (directUtc)
        return;
    if (profile == SHORE) {
        if (!peer.base && !peer.carrierSense && peer.synchronization >= 2 && mmsi != synchronizationPeer)
            lastQualification = simTime();
        if (!peer.base && peer.synchronization != 0)
            return;
    }
    const auto slotLength = FRAME_SECONDS / double(AIS_SLOTS_PER_FRAME);
    if (isCarrierSense()) {
        const auto oldAnchor = clockAnchor;
        const auto own = reporting->getMotion();
        const auto distance = distanceNm(own.longitude, own.latitude, peer.longitude, peer.latitude);
        if (!peer.carrierSense && std::isfinite(distance)) {
            const auto speed = receivers[0]->getMedium()->getPropagation()->getPropagationSpeed().get();
            const auto estimate = arrival.dbl() - distance * 1852 / speed;
            const auto reference = phaseSamples.empty() ? clockAnchor.dbl() : phaseSamples.front().second;
            phaseSamples.emplace_back(simTime(), reference + std::remainder(estimate - reference, slotLength));
            while (phaseSamples.front().first < simTime() - SimTime(60))
                phaseSamples.pop_front();
            double average = 0;
            for (const auto& sample : phaseSamples)
                average += sample.second;
            clockAnchor = SimTime(average / phaseSamples.size());
            lastPhaseSource = simTime();
            peerAdjustedClock = false;
        }
        else if (peer.carrierSense && (phaseSamples.empty() || simTime() - lastPhaseSource >= SimTime(30))) {
            const auto estimate = arrival.dbl() - aisBitTime(20).dbl();
            clockAnchor += SimTime(std::remainder(estimate - clockAnchor.dbl(), slotLength));
            peerAdjustedClock = true;
        }
        if (clockAnchor != oldAnchor && scheduler->isScheduled() && scheduler->getKind() != PLAN) {
            cancelEvent(scheduler);
            schedulePlan(simTime());
        }
        return;
    }
    const bool twice = peer.previous > SIMTIME_ZERO && simTime() - peer.previous <= SimTime(40);
    // Annex 2 Table 9 assigns distinct source priorities to base relays and
    // mobile semaphores even though both produce synchronization state 3.
    auto source = SynchronizationSource::NONE;
    if (!peer.carrierSense) {
        if (peer.synchronization == 0)
            source = SynchronizationSource::UTC_DIRECT;
        else if (twice && peer.base)
            source = SynchronizationSource::BASE_STATION;
        else if (twice && peer.synchronization == 2)
            source = SynchronizationSource::BASE_RELAY;
        else if (twice && peer.synchronization == 3 && !peer.classB)
            source = SynchronizationSource::MOBILE_SEMAPHORE;
    }
    if (source == SynchronizationSource::NONE) {
        if (synchronizationPeer == mmsi)
            clearSynchronizationSource();
        return;
    }
    if (synchronizationPeer && synchronizationPeer != mmsi) {
        if (source > synchronizationSource)
            return;
        const auto& current = peers.at(synchronizationPeer);
        if (source == synchronizationSource &&
            (peer.heardCount < current.heardCount || (peer.heardCount == current.heardCount && mmsi > synchronizationPeer)))
            return;
    }
    const auto oldSlot = slotAt(arrival + aisBitTime(3));
    auto alignedSlot = oldSlot;
    if (timeout == 2 || timeout == 4 || timeout == 6)
        alignedSlot = oldSlot - frameSlot(oldSlot) + submessage;
    const auto oldAnchor = clockAnchor;
    clockAnchor = arrival - aisBitTime(alignedSlot * AIS_BITS_PER_SLOT);
    if (std::abs((oldAnchor - clockAnchor).dbl()) > slotLength / 2) {
        slots.shift(alignedSlot - oldSlot);
        reusedUntil.clear();
        announcedSlots = {-1, -1};
        clearPositionMigration();
        for (auto& allocations : ownSlots)
            allocations.clear();
    }
    synchronization = source == SynchronizationSource::UTC_DIRECT ? 1 : source == SynchronizationSource::BASE_STATION ? 2 : 3;
    synchronizationPeer = mmsi;
    synchronizationSource = source;
    if (scheduler->isScheduled() && scheduler->getKind() != PLAN) {
        cancelEvent(scheduler);
        schedulePlan(simTime());
    }
}

void AisMac::clearSynchronizationSource()
{
    synchronizationPeer = 0;
    synchronizationSource = SynchronizationSource::NONE;
    synchronization = 3;
}

void AisMac::updateTiming()
{
    const auto now = simTime();
    if (synchronizationPeer) {
        const auto& source = peers.at(synchronizationPeer);
        const auto newestRequired = synchronizationSource == SynchronizationSource::UTC_DIRECT ? source.last : source.previous;
        if (now - newestRequired >= SimTime(40))
            clearSynchronizationSource();
    }
    if (isCarrierSense() && !phaseSamples.empty() && now - lastPhaseSource >= SimTime(30)) {
        phaseSamples.clear();
        if (!peerAdjustedClock)
            clockAnchor = internalClockAnchor;
    }
    const bool assignmentExpired = assigned && assignmentExpiry != SIMTIME_ZERO && assignmentExpiry <= now;
    if (assignmentExpired) {
        assigned = false;
        txMode = 0;
        assignedSlotIncrement = 0;
        assignedSlotFrames = 0;
        assignedInterval = SIMTIME_ZERO;
        assignmentExpiry = SIMTIME_ZERO;
        entryUntil = now + SimTime(60);
    }
    updateCongestion(slotAt(now));
    const auto wasChanging = changingCourse;
    simtime_t nominalClassBSoInterval;
    const auto newInterval = getReportingInterval(assignmentExpired, &nominalClassBSoInterval);
    const bool classBSoRateChanged = nominalClassBSoInterval != classBSoNominalInterval;
    classBSoNominalInterval = nominalClassBSoInterval;
    if (classBSoRateChanged)
        positionCourseRate = false;
    if (profile == CLASS_A && lastQualification > SIMTIME_ZERO && now - lastQualification >= SimTime(180))
        lastQualification = SIMTIME_ZERO;
    if (profile == CLASS_A && assignedSlotIncrement != 0 && newInterval < assignedInterval) {
        assignedSlotIncrement = 0;
        assignedSlotFrames = 0;
        nominalPosition = std::min(nominalPosition, now + newInterval);
        if (scheduler->isScheduled() && scheduler->getKind() == TRANSMIT && pendingMessage == 1) {
            cancelEvent(scheduler);
            schedulePlan(now);
        }
    }
    if (profile == CLASS_A && !wasChanging && changingCourse && sentFirstPosition &&
        newInterval >= SimTime(6) && newInterval < SimTime(180)) {
        supplementalPosition = now;
        supplementalRemaining = 1;
    }
    if (newInterval != positionInterval) {
        const bool courseOnly = profile == CLASS_B_SO && !classBSoRateChanged && congestionChangedAt != now &&
            (positionCourseRate || (changingCourse && !wasChanging));
        if (profile == CLASS_B_SO)
            positionCourseRate = courseOnly && changingCourse;
        const bool autonomous = isMobile() && !isCarrierSense() && !assigned && txMode == 0 && now >= entryUntil &&
            sentFirstPosition && !courseOnly;
        const bool leavingSotdma = autonomous && positionInterval <= SimTime(30) && newInterval > SimTime(30);
        const bool migrate = autonomous && positionInterval <= SimTime(30) && newInterval <= SimTime(30);
        if (!migrate && (newInterval < positionInterval || assigned))
            nominalPosition = std::min(nominalPosition, now + newInterval);
        positionInterval = newInterval;
        if (migrate)
            positionMigrationRequested = true;
        else {
            clearPositionMigration();
            if (leavingSotdma) {
                for (int band = 0; band < 2; ++band) {
                    for (auto it = ownSlots[band].upper_bound(slotAt(now)); it != ownSlots[band].end(); ++it)
                        retiringSlots[band].insert(it->first);
                    if (announcedSlots[band] > slotAt(now))
                        retiringSlots[band].insert(announcedSlots[band]);
                }
                drainingPositionReservations = true;
            }
            announcedSlots = {-1, -1};
            for (auto& allocations : ownSlots)
                allocations.clear();
        }
    }
}

int AisMac::getReceivedStationCount() const
{
    const auto now = simTime();
    return std::min<std::ptrdiff_t>(0x3FFF, std::count_if(peers.begin(), peers.end(), [&](const auto& entry) {
        return now - entry.second.lastHeard < SimTime(9 * FRAME_SECONDS);
    }));
}

simtime_t AisMac::getReportingInterval(bool assignmentExpired, simtime_t *unturnedClassBSoInterval)
{
    const auto now = simTime();
    if (profile == SHORE)
        return lastQualification != SIMTIME_ZERO && now - lastQualification < SimTime(180) ?
            aisBitTime(125 * AIS_BITS_PER_SLOT) : SimTime(10);
    const auto motion = reporting->getMotion();
    const auto speed = motion.speedKnots;
    const auto direction = std::isfinite(motion.heading) ? motion.heading : speed > 2 ? motion.course : NaN;
    while (!headingSamples.empty() && headingSamples.front().first < now - SimTime(30))
        headingSamples.pop_front();
    if (!isCarrierSense() && std::isfinite(direction)) {
        double x = 0, y = 0;
        for (const auto& sample : headingSamples) {
            x += std::cos(sample.second * M_PI / 180);
            y += std::sin(sample.second * M_PI / 180);
        }
        if (!headingSamples.empty()) {
            const auto difference = std::abs(std::remainder(direction - std::atan2(y, x) * 180 / M_PI, 360));
            if (difference > 5) {
                changingCourse = true;
                quieterSince = SIMTIME_ZERO;
            }
            else if (difference < 5) {
                if (quieterSince == SIMTIME_ZERO)
                    quieterSince = now;
                else if (now - quieterSince > SimTime(20))
                    changingCourse = false;
            }
        }
        if (headingSamples.empty() || headingSamples.back().first < now)
            headingSamples.emplace_back(now, direction);
    }
    else
        changingCourse = false;

    simtime_t interval;
    if (profile == CLASS_A) {
        const auto status = reporting->par("navigationStatus").intValue();
        if ((status == 1 || status == 5) && (!std::isfinite(speed) || speed <= 3)) {
            const auto separation = std::abs(std::remainder(motion.heading - motion.course, 360));
            while (!courseSamples.empty() && courseSamples.front().first < now - SimTime(10))
                courseSamples.pop_front();
            const auto stableCourse = std::all_of(courseSamples.begin(), courseSamples.end(), [&](const auto& sample) {
                return std::abs(std::remainder(sample.second - motion.course, 360)) <= 10;
            });
            if (std::isfinite(motion.course) && (courseSamples.empty() || courseSamples.back().first < now))
                courseSamples.emplace_back(now, motion.course);
            const bool dragging = status == 1 && speed > 0.2 && separation > 90 && stableCourse;
            if (dragging && anchorDraggingSince == SIMTIME_ZERO)
                anchorDraggingSince = now;
            else if (!dragging)
                anchorDraggingSince = SIMTIME_ZERO;
            interval = SimTime(dragging && now - anchorDraggingSince >= SimTime(10) ? 10 : 180);
        }
        else if (speed > 23)
            interval = SimTime(2);
        else {
            courseSamples.clear();
            anchorDraggingSince = SIMTIME_ZERO;
            interval = SimTime(speed > 14 ? 6 : 10);
        }
    }
    else if (isCarrierSense())
        interval = SimTime(speed > 14 ? 15 : speed > 2 ? 30 : 180);
    else {
        const auto fast = SimTime(congested ? 15 : 5);
        const auto nominal = speed > 23 ? fast : speed > 14 ? SimTime(congested ? 30 : 15) : SimTime(speed > 2 ? 30 : 180);
        if (unturnedClassBSoInterval)
            *unturnedClassBSoInterval = nominal;
        interval = speed > 14 && changingCourse ? fast : nominal;
    }

    if (profile == CLASS_A && (synchronization == 1 || synchronization == 3)) {
        const auto mmsi = reporting->par("mmsi").intValue();
        const auto heard = getReceivedStationCount();
        const auto callsForSemaphore = std::any_of(peers.begin(), peers.end(), [&](const auto& entry) {
            return entry.first != synchronizationPeer && !entry.second.carrierSense &&
                entry.second.synchronization == 3 && entry.second.last > SIMTIME_ZERO && now - entry.second.last < SimTime(40);
        });
        const auto higherPriorityPeer = std::any_of(peers.begin(), peers.end(), [&](const auto& entry) {
            return !entry.second.base && !entry.second.classB &&
                (entry.second.synchronization == 1 || entry.second.synchronization == 3) &&
                entry.second.last > SIMTIME_ZERO && now - entry.second.last < SimTime(40) &&
                (entry.second.heardCount > heard || (entry.second.heardCount == heard && entry.first < mmsi));
        });
        if (callsForSemaphore && !higherPriorityPeer)
            lastQualification = now;
    }
    // Semaphore reports already have their own three-minute qualification hold.
    const bool semaphoreHold = profile == CLASS_A && lastQualification > SIMTIME_ZERO;
    const bool semaphoreExpired = semaphoreHold && now - lastQualification >= SimTime(180);
    if (semaphoreHold && !semaphoreExpired)
        interval = SimTime(2);
    if (assigned && assignedInterval > SIMTIME_ZERO)
        interval = profile == CLASS_A ? std::min(interval, assignedInterval) : assignedInterval;
    if (!semaphoreExpired && !isCarrierSense() && !assigned && !assignmentExpired && !changingCourse && congestionChangedAt != now &&
        std::isfinite(speed) && positionInterval > SIMTIME_ZERO && interval > positionInterval) {
        if (slowerSince == SIMTIME_ZERO)
            slowerSince = now;
        if (now - slowerSince < SimTime(180))
            return positionInterval;
    }
    else
        slowerSince = SIMTIME_ZERO;
    return interval;
}

void AisMac::updateCongestion(int64_t slot)
{
    if (profile != CLASS_B_SO)
        return;
    const auto frame = (slot - frameSlot(slot)) / AIS_SLOTS_PER_FRAME;
    if (lastCongestionFrame != -1 && lastCongestionFrame < frame) {
        const auto previousCongested = congested;
        int free = 0;
        const auto previous = (frame - 1) * AIS_SLOTS_PER_FRAME;
        for (const auto frequency : frequencies)
            for (int i = 0; i < AIS_SLOTS_PER_FRAME; ++i)
                free += !slots.find(frequency, previous + i);
        busyFrames = free < AIS_SLOTS_PER_FRAME ? busyFrames + 1 : 0;
        quietFrames = free >= 2 * AIS_SLOTS_PER_FRAME * 0.65 ? quietFrames + 1 : 0;
        if (busyFrames >= 4)
            congested = true;
        if (quietFrames >= 4)
            congested = false;
        emit(evaluatedFrameSignal, intval_t(frame - 1));
        emit(occupancyFrequencyASignal, intval_t(frequencies[0]));
        emit(occupancyFrequencyBSignal, intval_t(frequencies[1]));
        emit(knownOccupiedSlotCountSignal, intval_t(2 * AIS_SLOTS_PER_FRAME - free));
        if (previousCongested != congested) {
            congestionChangedAt = simTime();
            emit(congestionStateChangedSignal, congested);
        }
    }
    lastCongestionFrame = frame;
}

void AisMac::clearPositionMigration()
{
    positionMigrationRequested = false;
    positionMigration.reset();
    useMigratedReservations = false;
    if (drainingPositionReservations) {
        for (auto& releases : retiringSlots)
            releases.clear();
        drainingPositionReservations = false;
    }
}

AisMac::MigrationSlot AisMac::selectMigrationSlot(int channel, int64_t nominal, int64_t increment, int64_t first)
{
    // See Table 16. The same-channel increment is twice NI.
    const auto margin = increment / 20;
    first = std::max(first, nominal - margin);
    const auto last = nominal + margin;
    const auto frequency = frequencies[channel];
    for (auto it = ownSlots[channel].lower_bound(first); it != ownSlots[channel].end() && it->first <= last; ++it) {
        const auto other = ownSlots[1 - channel].lower_bound(it->first - 1);
        const auto otherTarget = positionMigration ? positionMigration->next[1 - channel].slot : -1;
        if (!slots.hasShoreReservation(frequency, it->first, 1) &&
            !conflictsWithBroadcastReservation(channel, it->first, 1) &&
            (other == ownSlots[1 - channel].end() || other->first > it->first + 1) &&
            (otherTarget < 0 || std::abs(it->first - otherTarget) > 1))
            return {nominal, it->first};
    }
    return {nominal, selectSlot(SelectionPurpose::FUTURE_RESERVATION, channel, first, last, 1, nullptr, true)};
}

std::optional<AisMac::PositionMigration> AisMac::preparePositionMigration(bool& itdma, uint32_t& state)
{
    const auto channel = pendingChannel;
    const auto other = 1 - channel;
    const auto slot = pendingSlot;
    const auto allocation = ownSlots[channel].find(slot);
    auto migration = positionMigration;
    if (positionMigrationRequested) {
        auto nominal = pendingNominalSlot < 0 ? slot : pendingNominalSlot;
        if (allocation != ownSlots[channel].end())
            nominal = allocation->second.nominal;
        else if (slot == announcedSlots[channel]) {
            const auto recurrence = ownSlots[channel].find(slot + AIS_SLOTS_PER_FRAME);
            if (recurrence != ownSlots[channel].end())
                nominal = recurrence->second.nominal - AIS_SLOTS_PER_FRAME;
        }
        const auto increment = std::llround(positionInterval.dbl() * 2 * AIS_SLOTS_PER_FRAME / FRAME_SECONDS);
        migration = PositionMigration{increment, {}, {}};
        migration->start[channel] = nominal;
        migration->start[other] = nominal + (increment + 1) / 2;
        migration->next[channel] = {nominal, slot};
        migration->next[other] = selectMigrationSlot(other, migration->start[other], increment, slot + 2);
    }

    pendingNominalSlot = migration->next[channel].nominal;
    const auto nextNominal = pendingNominalSlot + migration->increment;
    auto& next = migration->next[channel];
    const auto age = pendingNominalSlot - migration->start[channel];
    if (age > 0 && age % AIS_SLOTS_PER_FRAME == 0)
        next = {};
    else
        next = selectMigrationSlot(channel, nextNominal, migration->increment, slot + 1);
    itdma = next.slot >= 0 && ownSlots[channel].count(next.slot) == 0;
    if (itdma)
        state = (uint32_t(synchronization) << 17) | ((next.slot - slot) << 4) | 1;
    else
        state = encodeSotdmaState(slot, allocation == ownSlots[channel].end() ? 1 : std::max(1, allocation->second.countdown));
    return migration;
}

void AisMac::commitPositionMigration(PositionMigration migration, bool itdma)
{
    if (positionMigrationRequested)
        for (auto& band : ownSlots)
            for (auto& [slot, allocation] : band)
                allocation.migrated = false;
    auto& allocations = ownSlots[pendingChannel];
    if (announcedSlots[pendingChannel] == pendingSlot)
        announcedSlots[pendingChannel] = -1;
    const auto allocation = allocations.find(pendingSlot);
    const int countdown = allocation == allocations.end() ? 0 : allocation->second.countdown;
    if (allocation != allocations.end())
        allocations.erase(allocation);
    if (!itdma || countdown > 0) {
        const auto recurrence = pendingSlot + AIS_SLOTS_PER_FRAME;
        allocations.insert_or_assign(recurrence,
            PositionAllocation{std::max(1, countdown) - 1, pendingNominalSlot + AIS_SLOTS_PER_FRAME, true});
    }
    if (itdma) {
        const auto next = migration.next[pendingChannel];
        allocations.insert_or_assign(next.slot, PositionAllocation{1, next.nominal, true});
        allocations.insert_or_assign(next.slot + AIS_SLOTS_PER_FRAME, PositionAllocation{0, next.nominal + AIS_SLOTS_PER_FRAME, true});
    }
    positionMigrationRequested = false;
    if (migration.next[0].nominal < 0 && migration.next[1].nominal < 0) {
        const auto now = pendingSlot;
        for (int band = 0; band < 2; ++band) {
            for (auto it = ownSlots[band].begin(); it != ownSlots[band].end(); ) {
                if (!it->second.migrated) {
                    if (it->first > now) {
                        retiringSlots[band].insert(it->first);
                        drainingPositionReservations = true;
                    }
                    it = ownSlots[band].erase(it);
                }
                else
                    ++it;
            }
        }
        positionMigration.reset();
        useMigratedReservations = true;
    }
    else
        positionMigration = migration;
}

uint32_t AisMac::makeCommunicationState(int64_t slot, int channel, bool itdma, CommunicationUpdate& update)
{
    const auto sync = uint32_t(synchronization) << 17;
    if (itdma) {
        const auto delay = std::llround(positionInterval.dbl() * 2 * AIS_SLOTS_PER_FRAME / FRAME_SECONDS);
        const auto candidate = selectSlot(SelectionPurpose::FUTURE_RESERVATION, channel, slot + delay, slot + delay + 8, 1);
        if (candidate < 0 || candidate - slot > 16383)
            return sync;
        update.announcedSlot = candidate;
        const auto offset = candidate - slot;
        const bool keep = simTime() < entryUntil && positionInterval <= SimTime(30);
        if (keep)
            update.allocation.emplace(candidate + AIS_SLOTS_PER_FRAME,
                PositionAllocation{intuniform(3, 7), slot + delay + AIS_SLOTS_PER_FRAME});
        return sync | ((offset & 0x1FFF) << 4) | (offset >= 8192 ? 5 << 1 : 0) | keep;
    }
    if (profile == SHORE) {
        const auto parity = (slot / 125) % 2;
        return parity == 0 ? sync | (2 << 14) | frameSlot(slot) :
            sync | (3 << 14) | getReceivedStationCount();
    }
    const auto& allocations = ownSlots[channel];
    const auto allocation = allocations.find(slot);
    const auto nominal = allocation == allocations.end() ?
        (pendingNominalSlot < 0 ? slot : pendingNominalSlot) : allocation->second.nominal;
    const auto countdown = assignedSlotFrames > 0 ? assignedSlotFrames :
        allocation == allocations.end() ? intuniform(3, 7) : allocation->second.countdown;
    if (allocation != allocations.end())
        update.removedSlot = slot;
    if (countdown == 0) {
        const auto nextNominal = nominal + AIS_SLOTS_PER_FRAME;
        const auto margin = int64_t(positionInterval.dbl() * AIS_SLOTS_PER_FRAME / (10 * FRAME_SECONDS));
        const auto first = useMigratedReservations ? nextNominal - margin : slot + AIS_SLOTS_PER_FRAME;
        const auto last = useMigratedReservations ? nextNominal + margin : slot + AIS_SLOTS_PER_FRAME + 8;
        const auto candidate = selectSlot(SelectionPurpose::FUTURE_RESERVATION, channel, first, last, 1,
            nullptr, useMigratedReservations);
        if (candidate >= 0)
            update.allocation.emplace(candidate, PositionAllocation{intuniform(3, 7), nextNominal});
        return sync | (candidate < 0 ? 0 : candidate - slot);
    }
    if (assignedSlotIncrement == 0)
        update.allocation.emplace(slot + AIS_SLOTS_PER_FRAME, PositionAllocation{countdown - 1, nominal + AIS_SLOTS_PER_FRAME});
    return encodeSotdmaState(slot, countdown);
}

uint32_t AisMac::encodeSotdmaState(int64_t slot, int countdown) const
{
    uint32_t submessage = 0;
    if (countdown == 2 || countdown == 4 || countdown == 6)
        submessage = frameSlot(slot);
    else if (countdown >= 3)
        submessage = getReceivedStationCount();
    else if (directUtc) {
        const auto utc = int64_t(par("utcEpoch").doubleValue() + simTime().dbl());
        submessage = ((utc / 3600 % 24) << 9) | ((utc / 60 % 60) << 2);
    }
    return (uint32_t(synchronization) << 17) | (countdown << 14) | submessage;
}

Ptr<AisDataLinkManagement> AisMac::makeShoreReservation(int channel, int64_t slot) const
{
    const auto phase = int(par("shoreSlot").intValue()) % 125;
    const auto toReport = (phase - slot % 125 + 125) % 125;
    const auto toRefresh = (phase + 4 + channel * 2 - slot % 125 + 125) % 125;
    auto message = makeShared<AisDataLinkManagement>();
    message->setMmsi(reporting->par("mmsi").intValue());
    const auto count = shoreReservations[channel].size() + 2;
    message->setChunkLength(b(((40 + 30 * count + 7) / 8) * 8));
    message->setReservationsArraySize(count);
    auto report = message->getReservations(0);
    report.offset = (toReport == 0 ? 125 : toReport);
    report.slotCount = 1;
    report.timeoutMinutes = 1;
    report.increment = 125;
    message->setReservations(0, report);
    auto refresh = report;
    refresh.offset = (toRefresh == 0 ? 125 : toRefresh);
    message->setReservations(1, refresh);
    for (size_t i = 0; i < shoreReservations[channel].size(); ++i) {
        auto configured = shoreReservations[channel][i];
        const auto period = configured.increment == 0 ? AIS_SLOTS_PER_FRAME : configured.increment;
        configured.offset = (configured.offset % period - frameSlot(slot) % period + period) % period;
        if (configured.offset == 0)
            configured.offset = period;
        message->setReservations(i + 2, configured);
    }
    return message;
}

void AisMac::loadShoreReservations()
{
    const auto shoreSlot = par("shoreSlot").intValue();
    if (shoreSlot < 0 || shoreSlot >= AIS_SLOTS_PER_FRAME)
        throw cRuntimeError("AIS shoreSlot must be within one frame");
    for (auto& blocks : shoreReservations)
        blocks.clear();
    for (const auto node : par("shoreReservations").xmlValue()->getChildrenByTagName("block")) {
        const auto channelText = node->getAttribute("channel");
        const auto channel = channelText && !strcmp(channelText, "A") ? 0 :
            channelText && !strcmp(channelText, "B") ? 1 : -1;
        if (channel < 0 || shoreReservations[channel].size() >= 2)
            throw cRuntimeError("Expected A or B and at most two additional AIS reservation blocks per channel");
        const auto read = [&](const char *name, int min, int max) {
            const auto value = node->getAttribute(name);
            char *end = nullptr;
            const auto field = value ? strtol(value, &end, 10) : -1;
            if (!value || end == value || *end != '\0' || field < min || field > max)
                throw cRuntimeError("Invalid AIS reservation block attribute '%s'", name);
            return uint32_t(field);
        };
        AisReservation block;
        block.offset = read("slot", 0, AIS_SLOTS_PER_FRAME - 1);
        block.slotCount = read("count", 1, 5);
        block.timeoutMinutes = read("lifetime", 1, 7);
        block.increment = read("increment", 0, 2047);
        if (block.increment != 0 && block.increment < block.slotCount)
            throw cRuntimeError("AIS reservation block repeats before it ends");
        shoreReservations[channel].push_back(block);
    }
}

void AisMac::loadCommands()
{
    auto root = par("shoreCommands").xmlValue();
    for (auto node : root->getChildrenByTagName("command")) {
        const auto time = node->getAttribute("time");
        const auto channelText = node->getAttribute("channel");
        const auto data = node->getAttribute("payload");
        if (!time || !channelText || !data)
            throw cRuntimeError("AIS shore commands require time, channel and payload attributes");
        const auto due = SimTime::parse(time);
        const int channel = !strcmp(channelText, "A") ? 0 : !strcmp(channelText, "B") ? 1 : -1;
        const auto count = strlen(data);
        if (channel < 0 || count == 0 || count % 2 != 0)
            throw cRuntimeError("Invalid AIS shore command channel or hexadecimal payload");
        std::vector<uint8_t> bytes;
        for (size_t i = 0; i < count; i += 2) {
            if (!std::isxdigit(static_cast<unsigned char>(data[i])) || !std::isxdigit(static_cast<unsigned char>(data[i + 1])))
                throw cRuntimeError("Invalid AIS shore command hexadecimal payload");
            bytes.push_back(std::stoi(std::string(data + i, 2), nullptr, 16));
        }
        Packet packet("AIS shore command", makeShared<BytesChunk>(bytes));
        auto payload = decodeAisPayload(packet);
        if (!payload || (payload->getMessageId() != 16 && payload->getMessageId() != 22 && payload->getMessageId() != 23) ||
            payload->getMmsi() != reporting->par("mmsi").intValue())
            throw cRuntimeError("Invalid AIS shore command type or sender MMSI");
        if (due >= simTime())
            commands.push_back({due, channel, payload});
    }
    std::stable_sort(commands.begin(), commands.end(), [](const auto& a, const auto& b) { return a.due < b.due; });
}

int AisMac::getCommandChannel(const Command& command) const
{
    unsigned heardChannels = 0;
    const auto addDestination = [&](uint32_t mmsi) {
        const auto peer = peers.find(mmsi);
        if (mmsi == 0 || peer == peers.end())
            return;
        if (peer->second.frequency == frequencies[0])
            heardChannels |= 1;
        else if (peer->second.frequency == frequencies[1])
            heardChannels |= 2;
    };
    if (const auto assignment = dynamicPtrCast<const AisAssignment>(command.payload)) {
        for (size_t i = 0; i < assignment->getAssignmentsArraySize(); ++i)
            addDestination(assignment->getAssignments(i).destination);
    }
    else if (const auto management = dynamicPtrCast<const AisAddressedChannelManagement>(command.payload)) {
        addDestination(management->getDestination1());
        addDestination(management->getDestination2());
    }
    if (heardChannels == 1)
        return 0;
    if (heardChannels == 2)
        return 1;
    return command.channel;
}

void AisMac::applyAssignment(const AisAssignment& assignment, int channel, int64_t slot)
{
    const auto mmsi = reporting->par("mmsi").intValue();
    static constexpr int increments[] = {0, 1125, 375, 225, 125, 75, 45};
    for (size_t i = 0; i < assignment.getAssignmentsArraySize(); ++i) {
        const auto& group = assignment.getAssignments(i);
        if (group.destination != mmsi || group.increment >= std::size(increments))
            continue;
        clearPositionMigration();
        txMode = 0;
        assigned = true;
        assignmentExpiry = SIMTIME_ZERO;
        assignedSlotIncrement = increments[group.increment];
        assignedSlotFrames = 0;
        if (group.increment == 0) {
            const auto reports = std::clamp(((group.offset + 19) / 20) * 20, 20U, 600U);
            assignedInterval = SimTime(600.0 / reports);
            positionChannel = channel;
        }
        else {
            assignedInterval = aisBitTime(assignedSlotIncrement * AIS_BITS_PER_SLOT);
            // Class A retains autonomous slot selection when it already reports faster (A7-3.14).
            if (profile == CLASS_A) {
                const auto effectiveInterval = getReportingInterval();
                if (effectiveInterval < assignedInterval) {
                    assignedSlotIncrement = 0;
                    nominalPosition = std::min(nominalPosition, simTime() + effectiveInterval);
                    continue;
                }
            }
            positionChannel = channel;
            for (int band = 0; band < 2; ++band) {
                auto& releases = retiringSlots[band];
                for (const auto& entry : ownSlots[band])
                    releases.insert(entry.first);
                ownSlots[band].clear();
                if (announcedSlots[band] >= 0)
                    releases.insert(announcedSlots[band]);
            }
            announcedSlots = {-1, -1};
            firstAssignedSlot = slot + group.offset;
            nominalPosition = atSlot(firstAssignedSlot) - aisBitTime(AIS_BITS_PER_SLOT);
            assignedSlotFrames = intuniform(3, 7);
        }
    }
    if (assigned && scheduler->isScheduled()) {
        cancelEvent(scheduler);
        schedulePlan(simTime());
    }
}

void AisMac::applyGroupAssignment(const AisGroupAssignment& report)
{
    const auto own = reporting->getMotion();
    if (own.longitude < report.getSouthWestLongitude() * 1000 || own.longitude > report.getNorthEastLongitude() * 1000 ||
        own.latitude < report.getSouthWestLatitude() * 1000 || own.latitude > report.getNorthEastLatitude() * 1000 ||
        report.getMode() > 2 || report.getReportingInterval() > 11)
        return;
    const auto type = report.getStationType();
    if (type != 0 && !((type == 1 && profile == CLASS_A) || (type == 2 && profile != CLASS_A) ||
            (type == 4 && profile == CLASS_B_SO) || (type == 5 && isCarrierSense())))
        return;
    if (report.getShipType() != 0 && report.getShipType() != reporting->par("shipType").intValue())
        return;
    const auto now = simTime();
    const auto code = report.getReportingInterval();
    if (code == 11 && profile != CLASS_A)
        return;
    const bool retainRate = (code == 9 || code == 10) && assigned;
    const bool startQuietTime = report.getQuietTime() != 0 && quietUntil <= now;
    if (retainRate && !startQuietTime && txMode == report.getMode())
        return;
    clearPositionMigration();
    static constexpr int intervals[] = {0, 600, 360, 180, 60, 30, 15, 10, 5};
    if (!retainRate) {
        if (code < std::size(intervals))
            assignedInterval = SimTime(intervals[code]);
        else if (code == 11)
            assignedInterval = SimTime(2);
        else if (code == 9) {
            assignedInterval = SIMTIME_ZERO;
            for (size_t i = 1; i < std::size(intervals); ++i) {
                if (SimTime(intervals[i]) < positionInterval) {
                    assignedInterval = SimTime(intervals[i]);
                    break;
                }
            }
        }
        else {
            assignedInterval = SIMTIME_ZERO;
            for (int i = std::size(intervals) - 1; i > 0; --i) {
                if (SimTime(intervals[i]) > positionInterval) {
                    assignedInterval = SimTime(intervals[i]);
                    break;
                }
            }
        }
        assignedSlotIncrement = 0;
        assignedSlotFrames = 0;
        assigned = true;
        assignmentExpiry = SIMTIME_ZERO;
    }
    txMode = report.getMode();
    if (startQuietTime)
        quietUntil = now + SimTime(60 * report.getQuietTime());
    else if (!retainRate && isCarrierSense() && assignedInterval > SIMTIME_ZERO)
        nominalPosition = now + SimTime(uniform(0, assignedInterval.dbl()));
    if (scheduler->isScheduled() && applicationAccess == BROADCAST_ITDMA && startQuietTime)
        reconsiderApplicationAccess();
    else if (scheduler->isScheduled()) {
        cancelEvent(scheduler);
        schedulePlan(now);
    }
}

namespace {

// 25 kHz simplex designators from RR Appendix 18 and M.1084-5 Annex 4.
int channelFrequency(int channel)
{
    if (channel == 2087)
        return NOMINAL_CHANNEL_A;
    if (channel == 2088)
        return NOMINAL_CHANNEL_B;
    const auto number = channel % 100;
    const bool lower = channel >= 1000 && channel < 1100;
    const bool upper = channel >= 2000 && channel < 2100;
    if (channel == number && (number == 6 || (number >= 8 && number <= 17) ||
            (number >= 67 && number <= 77) || number == 87 || number == 88))
        return number < 60 ? 156000000 + number * 50000 : 156025000 + (number - 60) * 50000;
    if (!lower && !upper)
        return 0;
    if (!((number >= 1 && number <= 28) || (number >= 60 && number <= 88)))
        return 0;
    const auto shipFrequency = number < 60 ? 156000000 + number * 50000 : 156025000 + (number - 60) * 50000;
    return shipFrequency + (upper ? 4600000 : 0);
}

} // namespace

const AisMac::Region *AisMac::findRegion(int longitude, int latitude) const
{
    // At a shared boundary the latest applicable command takes precedence.
    const auto now = simTime();
    for (auto region = regions.rbegin(); region != regions.rend(); ++region)
        if (now - region->received < SimTime(REGION_LIFETIME_SECONDS) &&
            longitude >= region->west * 1000 && longitude <= region->east * 1000 &&
            latitude >= region->south * 1000 && latitude <= region->north * 1000)
            return &*region;
    return nullptr;
}

void AisMac::rememberRegion(int west, int south, int east, int north, int channelA, int channelB, bool power)
{
    const auto first = channelFrequency(channelA);
    const auto second = channelFrequency(channelB);
    if (west < -108000 || east > 108000 || south < -54000 || north > 54000 ||
        west >= east || south >= north || first == 0 || second == 0 || first == second)
        return;
    regions.erase(std::remove_if(regions.begin(), regions.end(), [&](const Region& region) {
        return east > region.west && west < region.east && north > region.south && south < region.north;
    }), regions.end());
    if (regions.size() == 8) {
        auto position = reporting->getMotion();
        if (!hasPosition(position.longitude, position.latitude)) {
            position.longitude = (west + east) * 500;
            position.latitude = (south + north) * 500;
        }
        const auto distance = [&](const Region& region) {
            const auto longitude = std::clamp(position.longitude, region.west * 1000, region.east * 1000);
            const auto latitude = std::clamp(position.latitude, region.south * 1000, region.north * 1000);
            return distanceNm(position.longitude, position.latitude, longitude, latitude);
        };
        regions.erase(std::max_element(regions.begin(), regions.end(), [&](const Region& a, const Region& b) {
            return distance(a) < distance(b);
        }));
    }
    regions.push_back({west, south, east, north, {first, second}, power, simTime()});
    updateRegion();
}

void AisMac::updateRegion()
{
    const auto own = reporting->getMotion();
    const auto known = hasPosition(own.longitude, own.latitude);
    regions.erase(std::remove_if(regions.begin(), regions.end(), [&](const Region& region) {
        if (simTime() - region.received >= SimTime(REGION_LIFETIME_SECONDS))
            return true;
        if (!known)
            return false;
        const auto longitude = std::clamp(own.longitude, region.west * 1000, region.east * 1000);
        const auto latitude = std::clamp(own.latitude, region.south * 1000, region.north * 1000);
        return distanceNm(own.longitude, own.latitude, longitude, latitude) > 500;
    }), regions.end());
    std::array<int, 2> nextFrequencies{NOMINAL_CHANNEL_A, NOMINAL_CHANNEL_B};
    lowPower = false;
    if (const auto region = findRegion(own.longitude, own.latitude)) {
        nextFrequencies = region->frequencies;
        lowPower = region->lowPower;
    }
    if (frequencies != nextFrequencies) {
        const bool migrating = positionMigration || positionMigrationRequested || useMigratedReservations;
        clearPositionMigration();
        if (isCarrierSense())
            samplePower(simTime());
        for (int channel = 0; channel < 2; ++channel) {
            if (frequencies[channel] != nextFrequencies[channel]) {
                receivers[channel]->tune(Hz(nextFrequencies[channel]));
                announcedSlots[channel] = -1;
                if (migrating)
                    ownSlots[channel].clear();
                if (announcedStaticChannel == channel)
                    announcedStaticSlot = -1;
                noiseSamples[channel].clear();
            }
        }
        frequencies = nextFrequencies;
        if (scheduler->isScheduled() && applicationAccess == BROADCAST_ITDMA)
            reconsiderApplicationAccess();
        else if (scheduler->isScheduled() && scheduler->getKind() != PLAN) {
            cancelEvent(scheduler);
            schedulePlan(simTime());
        }
    }
}

std::unique_ptr<const ScalarNoise> AisMac::computePower(int channel, simtime_t start, simtime_t end) const
{
    const auto radio = receivers[channel];
    const auto medium = radio->getMedium();
    const auto position = radio->getAntenna()->getMobility()->getCurrentPosition();
    const std::unique_ptr<const IListening> listening(radio->getReceiver()->createListening(radio, start, end, position, position));
    const std::unique_ptr<const IInterference> interference(medium->computeInterference(radio, listening.get()));
    std::unique_ptr<const INoise> noise(medium->getAnalogModel()->computeNoise(listening.get(), interference.get()));
    const auto scalar = check_and_cast<const ScalarNoise *>(noise.get());
    noise.release();
    return std::unique_ptr<const ScalarNoise>(scalar);
}

void AisMac::samplePower(simtime_t now)
{
    if (now <= lastPowerSample || now < busyUntil)
        return;
    for (int channel = 0; channel < 2; ++channel) {
        auto& samples = noiseSamples[channel];
        const auto noise = computePower(channel, lastPowerSample, now);
        const math::Interval<simtime_t> window(math::Point<simtime_t>(lastPowerSample), math::Point<simtime_t>(now), 0b1, 0b0, 0b0);
        noise->getPower()->partition(window, [&](const auto& interval, const auto *powerFunction) {
            const auto end = std::get<0>(interval.getUpper());
            if (end > std::get<0>(interval.getLower())) {
                const auto power = powerFunction->getValue(interval.getLower());
                while (!samples.empty() && samples.back().power >= power)
                    samples.pop_back();
                samples.push_back({end, power});
            }
        });
        while (!samples.empty() && samples.front().end <= now - SimTime(60))
            samples.pop_front();
    }
    lastPowerSample = now;
}

} // namespace inet::ais
