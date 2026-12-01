IPv6 Router Advertisement Reachable Time
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The router variable of :cpp:`Ipv6InterfaceData` that ``getAdvReachableTime()``
and ``setAdvReachableTime()`` access holds milliseconds now, the value of the
Reachable Time field of a Router Advertisement as RFC 4861 Sections 4.2 and
6.2.1 define it. Its default, the macro ``IPv6_DEFAULT_ADV_REACHABLE_TIME``,
changes from 3600 to 3600000. Code that set the variable or used the macro in
seconds must multiply by 1000.
