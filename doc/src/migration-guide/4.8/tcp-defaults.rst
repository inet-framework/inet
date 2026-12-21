The Defaults of TCP and LegacyTcp
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The defaults of :ned:`Tcp` now follow the RFCs. For example, SACK, timestamps, window scaling,
delayed ACKs, Limited Transmit and the path MTU search are on, the MSS is 1460 bytes for IPv4 and
1440 bytes for IPv6, the initial window is ``"rfc3390"``, the algorithm is :ned:`TcpNewReno`, and
the loss detection is RACK-TLP. WHATSNEW lists all changed defaults with their old and new values.
So each simulation that uses TCP and does not set these parameters gets other results. The repairs
of TCP change the results too.

A simulation can use the new defaults, or it can keep the old values of the changed defaults with
:ned:`LegacyTcp`, which extends :ned:`Tcp`:

.. code-block:: ini

   **.tcp.typename = "LegacyTcp"

:ned:`LegacyTcp` is no copy of the TCP of INET 4.7. It has the repairs too, and it grows ``cwnd`` in
slow start only while the sender uses it. To keep the old value of only some parameters, set them in
the ini file; ``LegacyTcp.ned`` lists the old values. A parameter that the ini file sets takes
precedence over the defaults of :ned:`Tcp`, :ned:`LegacyTcp` and :ned:`LinuxTcp`.

The parameters ``increasedIWEnabled`` and ``ecnWillingness`` are removed. An ini file that sets them
still runs, but the line has no effect, and OMNeT++ gives a warning at the end of the run. Delete a
line with the value ``false``, and replace a line with the value ``true``:

.. code-block:: ini

   # INET 4.7
   **.tcp.increasedIWEnabled = true
   **.tcp.ecnWillingness = true

   # INET 4.8
   **.tcp.initialWindow = "rfc3390"
   **.tcp.tcpEcnMode = "rfc3168"

The new default of :par:`tcpEcnMode` is ``"passive"``: the host answers an ECN-setup SYN, but it
requests no ECN. To get the old behavior without ECN, set ``"off"``.

C++ code of a TCP algorithm needs these changes:

- The state variable ``increased_IW_enabled`` is removed.
  :cpp:`TcpAlgorithmBase::getInitialWindow()` gives the initial window in bytes, from
  :par:`initialWindow` and :par:`initialCwnd`.
- The state variable ``ecnWillingness`` stays, but it now only tells that the host answers an
  ECN-setup SYN. Whether the host requests ECN comes from ``ecnMode``, which holds a
  ``TCP_ECN_MODE_*`` value of :par:`tcpEcnMode`.

The classes ``TcpBaseAlg`` and ``TcpTahoeRenoFamily`` are now :cpp:`TcpAlgorithmBase` and
:cpp:`TcpClassicAlgorithmBase`. The old names stay as deprecated aliases in this release. The
sections "TCP Algorithms" and "The Class DcTcpFamily" give more changes for a TCP algorithm outside
INET.
