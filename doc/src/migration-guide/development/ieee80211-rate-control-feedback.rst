Migrating Custom IEEE 802.11 Rate Controllers
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Direct implementations of ``IRateControl`` must implement these hooks in addition
to the four-argument ``frameTransmitted`` overload:

.. code-block:: c++

   void frameTransmitted(Packet *frame, int retryCount, int totalRetryCount,
                         bool isSuccessful, bool isGivenUp) override;
   void rtsFrameTransmissionFailed(Packet *frame, int totalRetryCount,
                                   bool isGivenUp) override;

To preserve data-attempt behavior, forward the five-argument overload to the
four-argument overload using ``retryCount``, and give the RTS hook an empty body.
``RateControlBase`` provides both defaults. A subclass that defines the
four-argument overload can expose the inherited overload with
``using RateControlBase::frameTransmitted;``.

``totalRetryCount`` is cumulative for the packet and includes its RTS failures.
The data callback reports completion when ``isSuccessful`` or ``isGivenUp`` is
true. The RTS callback reports completion on exhaustion and its ``frame`` is
the protected data or management packet. All feedback borrows the packet until
the callback returns.
