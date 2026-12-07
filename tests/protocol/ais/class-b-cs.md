# Class B carrier-sense reports

C6 adds carrier-sense scheduling. A Class B CS vessel starts on the shared
medium and produces its first position report after initialization. The
test checks the fixed communication state and the static pair's common
channel and timing. This case observes nominal reporting.

A second fixture emits short bursts that end before the carrier-sense
decision. They cover all ten candidates for the first nominal report.
The next report transmits after the emitter stops.

The threshold fixture raises the background power on one band. The older
minimum ages out while the other band still rejects the same power. A
stronger interferer tests the upper threshold clamp.

[Class B CS reports](M13716AisClassBCsReports.test) · [Carrier sensing](M13716AisClassBCsSensing.test) · [Threshold](M13716AisClassBCsThreshold.test)
