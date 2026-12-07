# Shore control

C8 adds shore assignments and regional tuning. Each fixture starts a Class A
vessel and a nearby shore station. The assignment case sends a configured
Message 16 and observes Message 2, the new cadence and timeout. The channel
case sends Message 22 and checks transmit frequencies after the vessel
decodes it. The lifecycle case stops the vessel, starts it again and checks
for listen-only startup followed by network entry.

[Assignment](M13716AisShoreAssignments.test) · [Channel management](M13716AisShoreChannelManagement.test) · [Restart](M13716AisStationRestart.test)
