# JANUS underwater communication

Run `inet -u Cmdenv -c PointToPoint` from this directory. The scenarios use the original JANUS frequency band and an unextended baseline message.

| Config | What to observe |
| --- | --- |
| `PointToPoint` | A sensor 150 m below a buoy sends its first baseline at 2.2 s. The signal arrives 100 ms later and the buoy delivers it at 3.4 s. |
| `Contention` | Two sensors start 0.5 s apart and share a listener. The second sensor's last initial observation overlaps the first sensor's transmission. Compare its energy-busy windows with the later departures. |
| `MobileNodes` | The transmitter moves between stationary points 150 m and 300 m from the buoy. Compare the first two propagation delays, 100 ms and 200 ms. |

Use radio departure and arrival events to measure propagation delay. MAC channel power and busy vectors show how sensed energy affects access. The `baselineReceived:count` scalar records valid deliveries at each application.

The configured 1 µW is an equivalent reference-distance power. These configurations demonstrate the simulation's timing and interference rules. Prediction of modem range requires a calibrated acoustic model.
