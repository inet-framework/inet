The Removal of a Network Interface
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Before, a network interface that was deleted other than through
:cpp:`InterfaceTable::deleteInterface()`, for example with the ``delete-module`` command of
:ned:`ScenarioManager`, stayed in its interface table and in the message dispatchers. So the next
lookup used the deleted object. Now :cpp:`NetworkInterface::preDelete()` removes the interface from
its table and from the dispatchers, whatever deletes the interface.

:cpp:`IInterfaceTable` has the new pure virtual method :cpp:`removeInterface()`. It removes the
interface from the table without a delete of the interface, and it emits ``interfaceDeletedSignal``.
It is an error if the interface is not in the table:

.. code-block:: c++

   virtual void removeInterface(NetworkInterface *entry) = 0;

An implementation of :cpp:`IInterfaceTable` outside INET no longer compiles until it implements this
method. :cpp:`InterfaceTable::deleteInterface()` now only deletes the interface module, and the
interface then calls :cpp:`removeInterface()` itself.

:cpp:`IInterfaceRegistrationListener` has the new method :cpp:`handleUnregisterInterface()`, the
counterpart of :cpp:`handleRegisterInterface()`. Its default body is empty, so other listeners
compile as before. A listener that keeps something for each registered interface, for example a
gate, must override it and remove that, as :cpp:`MessageDispatcher` and :cpp:`Mpls` do:

.. code-block:: c++

   virtual void handleUnregisterInterface(const NetworkInterface& interface, cGate *out, cGate *in) override;

A module that subscribes to the interface signals on the network node also gets the signals of the
interface tables inside the node, and interface ids of different tables can be the same. The modules
of INET now ignore the signals of the other tables with :cpp:`isSignalForInterfaceTable()`. A module
outside INET that keeps state for each interface should do the same:

.. code-block:: c++

   void MyModule::receiveSignal(cComponent *source, simsignal_t signalID, cObject *obj, cObject *details)
   {
       if (!isSignalForInterfaceTable(obj, interfaceTable))
           return;
       ...
   }
