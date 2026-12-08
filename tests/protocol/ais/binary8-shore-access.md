# Shore Message 8 RATDMA access

The [arbitration fixture](M13716AisBinary8Arbitration.test) uses direct UTC
and seed 1. Runs 5–8 compare a configured 64-slot reservation with an
empty configuration and repeat both cases with a shore restart. The
fixture decodes the serialized payload from the real Message 20 transmit
event. AIS 1 slot 7028 lies in the preceding frame's advertised phase. It
is excluded with the live advertisement and admitted in the empty controls.

Runs 9 and 10 advertise a one-minute reservation, shut the shore station
down at 179.5 s, clear the reservation configuration while it is down, and
restart at 179.75 s. The last AIS 1 Message 20 carrying this block transmits
at slot 6629. Its decoded offset places the first reserved slot at 6648 and
its one-minute lifetime sets the exclusive limit at slot 8879. The 64-slot
recurrence reaches slot 9272 in the old phase after that limit. Run 9 submits
at 247.14 s, observes slot 9272 in the candidate set, and transmits Message
8 there on AIS 1 at 247.253333333333 s. Run 10 omits the request. Both runs
assert these fixed transmission times and channels around the request.

| Message | Time (s) | Channel |
| --- | ---: | --- |
| 20 | 246.773333333333 | AIS 1 |
| 4 | 250 | AIS 2 |
| 4 | 260 | AIS 1 |
| 20 | 263.493333333333 | AIS 2 |

The [lifecycle fixture](M13716AisBinary8Lifecycle.test) checks refusal when
only three candidates remain before the next fixed planning boundary and
checks the following Message 4 against a no-request control. The
[allowance fixture](M13716AisBinary8MobileAllowance.test) checks that the
shore station can transmit twenty-one Message 8 broadcasts in one frame.
