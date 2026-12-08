# Message 8 application service and mobile allowance

The [service test](M13716AisBinary8MobileAllowance.test) binds through the
ordinary optional application gates and verifies that a competing socket
gets a bind refusal. Each sender submits a successor after the previous
local confirmation. The receiver verifies the application octet and
alternation across the two physical frequencies. The sender checks that
the RF end calculated from the commitment time is within four seconds
of each accepted request.

Class A and Class B SO send twenty times in one frame. Their next request
is refused with the allowance result, including after closing and rebinding
the socket. A subsequent request succeeds in the next frame. The shore
variant sends twenty-one times in the same frame.

The fixture also transmits a single five-slot Message 8 burst from a
scripted radio. The application checks the decoded length and last octet.
W02 uses the shortest span that fits the received encoded burst under the
existing Annex 2 frame model. Message 8 carries no explicit slot count.

The [arbitration fixture](M13716AisBinary8Arbitration.test) varies the
submission time by one simulation tick on either side of the exact
four-second completion boundary. It checks the candidate window and the RF
end of the selected burst. A static-data update interrupts a pending
broadcast and the ordinary Class A static report subsequently transmits.
A Class B SO receive case counts one occupied slot after a single decoded
broadcast.

The shore cases compare an advertised 64-slot repeating reservation with
an empty configuration. An actual Message 20 is serialized and decoded
to identify its original phase. Slot 7028 remains excluded after frame
rollover and after a matched node restart only when the old advertisement
covers it.
