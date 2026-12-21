IEEE 802.11 Rate Control for Each Receiver
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A rate control now keeps a separate rate for each receiver. Before, it kept one rate for the module,
so the feedback of all peers changed the same rate. :cpp:`IRateControl::getRate()` therefore takes
the MAC address of the receiver:

.. code-block:: c++

   // INET 4.7
   virtual const physicallayer::IIeee80211Mode *getRate() = 0;

   // INET 4.8
   virtual const physicallayer::IIeee80211Mode *getRate(const MacAddress& receiverAddress) = 0;

The rate selection calls it only for a unicast frame, with the receiver address of that frame. A
group-addressed frame gets no acknowledgement, so it takes a mandatory rate, unless a fixed rate
applies. A model that only configures :ned:`AarfRateControl` or :ned:`OnoeRateControl` needs no
change.

A rate control outside INET that derives from :cpp:`RateControlBase` needs these changes:

- The member ``currentMode`` is removed. Keep the state for each receiver, for example in a
  ``std::map<MacAddress, State>``, as :cpp:`AarfRateControl` does. In :cpp:`frameTransmitted()` and
  :cpp:`frameReceived()`, get the key from :cpp:`getReceiverAddress()` of the frame.
- Start the state of a new receiver with :cpp:`getInitialMode()`. It gives the mode of the
  :par:`initialRate` parameter, or the fastest mandatory mode.
- :cpp:`emitDatarateChangedSignal()` takes the receiver and the new mode. The signal carries the
  receiver as its details, so a ``demux(datarateChanged)`` result filter can record a vector for
  each station. The statistic of all stations does not change.
- When the mode set changes, :cpp:`RateControlBase` no longer sets the initial mode. It calls
  :cpp:`resetRateControl()`, which has an empty default body. Override it to clear the state of all
  receivers.
