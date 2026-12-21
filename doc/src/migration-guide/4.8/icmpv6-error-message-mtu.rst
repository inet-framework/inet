The MTU of an ICMPv6 Packet Too Big Message
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A Packet Too Big message now carries the MTU of the outgoing interface, as RFC 4443 section 3.2
requires. Before, it carried 0. :cpp:`Icmpv6::sendErrorMessage()` therefore has the MTU as a new
last argument:

.. code-block:: c++

   // INET 4.7
   virtual void sendErrorMessage(Packet *datagram, Icmpv6Type type, int code);

   // INET 4.8
   virtual void sendErrorMessage(Packet *datagram, Icmpv6Type type, int code, int mtu = 0);

Only the type ``ICMPv6_PACKET_TOO_BIG`` reads the MTU. The argument has a default, so a call with
three arguments compiles as before. Change this C++ code outside INET:

- A call that sends ``ICMPv6_PACKET_TOO_BIG``: give the MTU of the next-hop link. Without it, the
  message carries an MTU of 0, as before.
- A subclass of :cpp:`Icmpv6` that overrides :cpp:`sendErrorMessage()`: add the argument ``int mtu``
  to the override. An override with the old arguments no longer overrides the method, and with the
  keyword ``override`` it does not compile.

The protected method :cpp:`Ipv6::sendIcmpError()` has the same new argument.
