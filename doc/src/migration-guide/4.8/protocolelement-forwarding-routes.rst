The Routes of the Forwarding Protocol Element
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Before, the protocol element :ned:`Forwarding` had a fixed test table for some addresses of the form
``10.0.0.x``. It took the outgoing interface from the submodule vector ``interface`` of the node, it
made a destination MAC address from the next-hop address, and it delivered each packet without a
route locally. Now the routes are parameters, and each other part of this behavior is removed. A
model that used :ned:`Forwarding` needs these changes:

- Give the routes in the new parameter :par:`routes`. Each route is
  ``destination nextHop [interface]``, and a ``;`` separates the routes.
- The interface of a route is an index into the interface table that the new parameter
  :par:`interfaceTableModule` names. Without that parameter, it is an interface id. Without an
  interface, :ned:`Forwarding` does not request one.
- :ned:`Forwarding` now puts the next-hop address into a :cpp:`NextHopAddressReq` tag, and the
  interface into an :cpp:`InterfaceReq` tag. Put the new element :ned:`NextHopMacResolver` before
  the element that writes the MAC header, for example :ned:`SendToMacAddress`. The resolver sets the
  destination MAC address from the next-hop address with its parameter :par:`neighbors`, a list of
  ``l3address macaddress`` pairs separated by ``;``.
- The parameter :par:`address` stays. :ned:`Forwarding` delivers locally only a packet for that
  address. It leaves the :cpp:`DestinationL3AddressHeader` on the packet, and
  :ned:`ReceiveAtL3Address` removes it.
- :ned:`Forwarding` drops a packet without a route, with the reason ``NO_ROUTE_FOUND``.

For example, the source node of ``examples/protocolelement/reliablemesh`` sends to ``10.0.0.4``
through ``10.0.0.2``, on the interface with the index 0 in its interface table:

.. code-block:: ini

   *.source.forwardingLayer.forwarding.address = "10.0.0.1"
   *.source.forwardingLayer.forwarding.routes = "10.0.0.4 10.0.0.2 0"
   *.source.interface.macResolver.neighbors = "10.0.0.2 0A-00-00-00-00-02"
