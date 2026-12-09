# Maritime AIS and ASM examples

Run the examples from this directory after building INET with the `Vdes` and `VdesExamples` features enabled.

```sh
inet --debug -u Cmdenv -f omnetpp.ini -c AsmBroadcast -r 0
inet --debug -u Cmdenv -f omnetpp.ini -c AisAsmOffloading -r 0,1
inet --debug -u Cmdenv -f omnetpp.ini -c CongestedHarbor -r 0,1
```

`AsmBroadcast` runs a Class A legacy vessel alongside integrated ships. One ship sends an autonomous ASM broadcast to shore. Shore advertises a fixed ASM slot and sends its own broadcast in that slot.

`AisAsmOffloading` sends the same six-byte broadcast from one vessel over AIS Message 8 in run 0 and ASM Message 2 in run 1. `CongestedHarbor` repeats the comparison with 12 vessels offering one broadcast each in a 275 ms interval. Each pair keeps its station types, locations, seed, application modules and observation window. The application receive logs show the source and decoded bytes.

The [verification record](../../doc/project/evidence/model/vdes/r1-verification.md) gives the measured delays, received bytes and occupied time in the selected runs.
