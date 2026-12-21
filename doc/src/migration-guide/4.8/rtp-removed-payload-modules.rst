The Removed RTP Payload Modules
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The NED types ``RTPAVProfilePayload10Sender``, ``RTPAVProfilePayload10Receiver``,
``RTPAVProfileSampleBasedAudioSender`` and ``RTPAVProfileSampleBasedAudioReceiver`` are removed.
Their C++ classes were in ``.off`` files and never compiled. Also, :cpp:`RtpProfile` creates the
module of payload type *N* from the NED type ``inet.transportlayer.rtp.RtpAvProfilePayloadNSender``
(and ``...Receiver``), so it never found these types. So an RTP session with payload type 10 never
worked, and no result changes.

A NED file that names one of the removed types now fails when it loads. Remove the type from the NED
file. The payload type that INET supports is 32 (MPEG video), with
:ned:`RtpAvProfilePayload32Sender` and :ned:`RtpAvProfilePayload32Receiver`; the RTP examples use
it. A sender and a receiver for another payload type need NED types with the names that
:cpp:`RtpProfile` looks for.
