# Shore control

C8 adds shore assignments and regional tuning. The assignment, channel and
lifecycle cases use a Class A vessel and a nearby shore station. The assignment case sends a configured
Message 16 and observes Message 2, the new cadence and timeout. The channel
case sends Message 22 and checks transmit frequencies after the vessel
decodes it. The lifecycle case stops the vessel, starts it again and checks
for listen-only startup followed by network entry.

[Assignment](M13716AisShoreAssignments.test) · [Channel management](M13716AisShoreChannelManagement.test) · [Restart](M13716AisStationRestart.test)

The [Class A precedence case](M13716AisClassAAssignmentPrecedence.test) assigns
30 s slots to a vessel with a 10 s autonomous cadence. It requires Message 2
and checks the gaps for more than one frame. The [addressed channel case](M13716AisAddressedShoreChannel.test)
compares the shore command's transmit channel with the last position report
received from its target, then checks the configured channel for an unheard
target. The [Class B “CS” quiet case](M13716AisClassBCsAssignmentQuiet.test)
repeats a relative rate with a 120 s quiet period and verifies that the ship
transmits before and after the period and stays silent during it.

The [assignment expiry case](M13716AisPostAssignmentCadence.test) gives a
constant-speed Class A vessel a 5 s reporting assignment. It checks that
the first autonomous report gaps after expiry return to the 10 s cadence.

The [Message 22 region case](M13716AisMessage22Regions.test) sends a base
station position and tagged AIS bursts through the scalar radio. It checks
both receive bands after each change. An addressed command outside all
regions and a geographic command with a reserved mode leave tuning alone.
A newer region takes precedence at a shared boundary. An addressed update
there must change that newer region and leave its neighbor intact. The
previous implementation fails when the vessel moves into the older region
because it applied the update there.

```mermaid
sequenceDiagram
    participant S as Shore transmitter
    participant V as Vessel at the shared boundary
    S->>V: Install west region
    S->>V: Install east region
    Note over V: East region controls tuning
    S->>V: Send addressed Message 22
    Note over V: Moving west restores the original west bands
    Note over V: Moving east selects the addressed bands
```

In the same case, adding a ninth region evicts the most distant existing
region. A new overlapping region removes its predecessor, as verified
from both the surviving and vacated areas. Two runs then check that the
vessel falls back to nominal channels when it travels more than 500 NM
from the region or when the update reaches 24 hours of age. The timed run
sends another addressed command after expiry and before the next cleanup.
The expired record cannot be renewed by this command.
