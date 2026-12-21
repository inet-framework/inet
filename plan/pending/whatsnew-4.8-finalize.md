# Finalize the INET 4.8 release notes and migration guide

Status: in progress (2026-12-21).

## Problem

The 4.8 section of `WHATSNEW` and of the migration guide has the provisional heading
"INET-4.8 (unreleased) — feature release". Eight incompatible changes that WHATSNEW lists have no
section in the migration guide. The release of December 2026 needs the final heading and these
sections. Rudolf then does the normal release steps (version number, tags, distribution); this plan
does not include them.

## Decisions

- The new sections go directly into `doc/src/migration-guide/4.8/`, the folder of the provisional
  release. `doc/whatsnew/README.md` lets a change edit the provisional text by hand. A file in
  `development/` would belong to the next version, and `fold` would have to move it.
- The user accepts the other, smaller gaps of the guide. Only the eight topics below get a section.
- The final heading is "INET-4.8 (December 2026) — feature release", without a day.
- All files are `.rst` documents, `WHATSNEW` and this plan, so the change is a trivial change
  (PR-LAND-TRIVIAL): branch push, the Push check, then the same commit to master.

## Steps

1. [ ] Write the eight sections, each fact checked in the source (`git diff v4.7.0..origin/master`):
   1. [ ] `applications-generic-app-request-tag.rst`: GenericAppMsg becomes the region tag
      GenericAppMsgReq.
   2. [ ] `physicallayer-radio-signals-and-path-loss.rst`: the IRadio, IRadioMedium, IPathLoss and
      Radio interfaces, apart from the SNIR (which has its section).
   3. [ ] `networklayer-interface-removal.rst`: IInterfaceTable::removeInterface() and
      IInterfaceRegistrationListener::handleUnregisterInterface().
   4. [ ] `protocolelement-forwarding-routes.rst`: the routes of Forwarding and NextHopMacResolver.
   5. [ ] `ieee80211-rate-control-per-receiver.rst`: IRateControl::getRate() and RateControlBase.
   6. [ ] `icmpv6-error-message-mtu.rst`: the MTU argument of Icmpv6::sendErrorMessage().
   7. [ ] `rtp-removed-payload-modules.rst`: the removed RTP NED types.
   8. [ ] `tcp-defaults.rst`: the new TCP defaults, LegacyTcp and the removed parameters.
2. [ ] Last touches of WHATSNEW: "See the migration guide." in the entries of the eight topics, and
   corrections that the source check finds.
3. [ ] Give the final heading with
   `whatsnew.py fold "INET-4.8 (unreleased) — feature release" --heading "INET-4.8 (December 2026) — feature release"`.
4. [ ] Build the migration guide with Sphinx and read the new sections.
5. [ ] Close the plan, land it as a trivial change, and give the commit to the user for Rudolf.

## Facts found

- The error text of TcpGenericServerApp says that GenericAppMsgReq "cannot run over TcpLwip". TcpLwip
  carries region tags since 4cf53b99a4, so the text is out of date. This is a source change and is
  not part of this plan.
