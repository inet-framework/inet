Concurrent Radio Signals and the Path Loss of a Reception
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A radio can now transmit and receive more than one signal at the same time, and a path loss model
computes the loss of one reception with its receiver. This changes C++ interfaces of the physical
layer. A model that only configures radios and path loss models in NED and ini files needs no
change. The section "The SNIR of a Time Interval" gives the changes of :cpp:`ISnir`.

The Path Loss
^^^^^^^^^^^^^

:cpp:`IPathLoss` has the new method :cpp:`computeReceptionPathLoss()`, which replaces the method
``computePathLoss(transmission, arrival)``. It knows the receiver radio, and it returns an
:cpp:`IReceptionPathLoss` object, which gives the loss factor at each frequency:

.. code-block:: c++

   // INET 4.7
   virtual double computePathLoss(const ITransmission *transmission, const IArrival *arrival) const;

   // INET 4.8
   virtual Ptr<const IReceptionPathLoss> computeReceptionPathLoss(const IRadio *receiverRadio,
           const ITransmission *transmission, const IArrival *arrival) const;

   // IReceptionPathLoss
   virtual double computePathLoss(Hz frequency) const;

The medium calls :cpp:`computeReceptionPathLoss()` one time for each reception, and it can evaluate
the result later. So the returned object can refer to the path loss model, but not to the
transmission, the arrival or the radios. A model that keeps a state for each link, for example a
correlated shadowing, finds that state in this call.

The form with only a distance, ``computePathLoss(propagationSpeed, frequency, distance)``, is now
``computeDistancePathLoss()``. It can return NaN if the distance alone does not give the loss.
Change a path loss model outside INET as follows:

- A model that derives from :cpp:`PathLossBase` and overrides only the distance form: rename the
  override to ``computeDistancePathLoss()``. The default of :cpp:`computeReceptionPathLoss()` in
  :cpp:`PathLossBase` evaluates it, so the results do not change.
- A model that overrides ``computePathLoss(transmission, arrival)``: override
  :cpp:`computeReceptionPathLoss()`, and return an object of a class that implements
  :cpp:`IReceptionPathLoss`. :cpp:`TwoRayGroundReflection`, :cpp:`TwoRayInterference` and
  :cpp:`LogNormalShadowing` are examples.
- Code that calls the path loss: call :cpp:`computeReceptionPathLoss()`, and then
  ``computePathLoss(frequency)`` of the result.

The constructor of :cpp:`FrequencyDependentAttenuationFunction` has the reception path loss as its
new second argument, after the radio medium.

The Radio and the Radio Medium
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

:cpp:`IRadio` has the new pure virtual methods :cpp:`getTransmissionsInProgress()` and
:cpp:`getReceptionsInProgress()`, which return a ``std::vector<const ITransmission *>``.
:cpp:`IRadioMedium` has the new pure virtual method ``computeInterference(receiver, listening)``,
which was a protected member of :cpp:`RadioMedium`. An implementation of these interfaces that does
not derive from :cpp:`Radio` and :cpp:`RadioMedium` must implement the new methods. The methods
:cpp:`getTransmissionInProgress()`, :cpp:`getReceptionInProgress()`,
:cpp:`getTransmittedSignalPart()` and :cpp:`getReceivedSignalPart()` stay. They throw an error while
more than one signal is in progress in their direction.

A class that derives from :cpp:`Radio` and uses its timers needs these changes:

- ``transmissionTimer`` is now the vector ``transmissionTimers``. The radio takes a free timer with
  :cpp:`getIdleTransmissionTimer()`, and :cpp:`isTransmissionTimer()` tells if a message is one of
  them.
- ``receptionTimer`` is now the vector ``attemptedReceptionTimers``. Call
  :cpp:`abandonAttemptedReceptions()` where the code set ``receptionTimer`` to ``nullptr``.
- :cpp:`continueTransmission()`, :cpp:`endTransmission()` and :cpp:`abortTransmission()` take the
  transmission timer as their argument.

:cpp:`RadioMedium::removeNonInterferingTransmissions()` no longer schedules its timer again. A
subclass that calls or overrides it must call
:cpp:`scheduleRemoveNonInterferingTransmissionsTimer()` after it, as
:cpp:`RadioMedium::handleMessage()` does.
