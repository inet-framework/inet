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
