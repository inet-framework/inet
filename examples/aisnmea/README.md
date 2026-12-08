# Live AIS NMEA output

Enable the optional AisNmeaLive feature on Linux and build INET. Bind a UDP listener to 127.0.0.1:40001, then run:

```sh
inet --debug -u Cmdenv -c LoopbackNmea -r 0
```

Each datagram contains one CRLF-terminated NMEA sentence received by the selected ship. The recorder also writes the sentences to `nmea.txt`. Set distinct local and destination ports for independent bridges. The real-time scheduler requires nanosecond or finer simulation resolution. UDP delivery is best effort.

Run the short loopback checks with `python3 -m unittest discover -s examples/aisnmea -p 'test_nmea_live.py'` from the repository root. The explicit multipart check runs a 130-second real-time simulation and requires pyais 3.3.1:

```sh
AIS_NMEA_MULTIPART=1 python3 -m unittest discover -s examples/aisnmea -p 'test_nmea_live.py' -k multipart
```

An optional manual check can point OpenCPN at the configured loopback destination port and display the received reports.
