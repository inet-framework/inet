The Request of the Generic TCP Applications
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The chunk :cpp:`GenericAppMsg` and its serializer :cpp:`GenericAppMsgSerializer` are removed.
Before, a request of :ned:`TcpBasicClientApp` and :ned:`TelnetApp` was a :cpp:`GenericAppMsg` chunk
at the start of the data, and the serializer wrote its fields as 17 bytes. Now the data of a request
is opaque, and the request is the region tag :cpp:`GenericAppMsgReq` on that data. The tag has the
fields ``requestLength``, ``expectedReplyLength``, ``replyDelay`` and ``serverClose``.
:ned:`TcpGenericServerApp` and :cpp:`TcpGenericServerThread` read the tag, and the reply is a
:cpp:`ByteCountChunk`.

C++ code that makes a request for these servers changes as follows:

.. code-block:: c++

   // INET 4.7
   const auto& payload = makeShared<GenericAppMsg>();
   payload->setChunkLength(B(requestLength));
   payload->setExpectedReplyLength(B(replyLength));
   payload->setReplyDelay(0);
   payload->setServerClose(false);

   // INET 4.8
   const auto& payload = makeShared<ByteCountChunk>(B(requestLength));
   const auto& req = payload->addTag<GenericAppMsgReq>();
   req->setRequestLength(B(requestLength));
   req->setExpectedReplyLength(B(replyLength));
   req->setReplyDelay(0);
   req->setServerClose(false);

Set ``requestLength`` to the length of the data. TCP can divide a request into more than one
segment, and it can put more than one request into one segment. So the server finds the start of a
request from the tag at offset 0 of its receive queue, and it waits until ``requestLength`` bytes
are there. C++ code that reads requests must do the same; ``TcpGenericServerApp::handleMessage()``
is an example:

.. code-block:: c++

   const auto& data = queue.peek(queue.getLength());
   const GenericAppMsgReq *req = nullptr;
   for (const auto& regionTag : data->getAllTags<GenericAppMsgReq>())
       if (regionTag.getOffset() == b(0))
           req = regionTag.getTag().get();

A request can now be shorter than 17 bytes, and no false header bytes go on the wire. So the packet
data fingerprints (``~tND``) of these applications change. A transport that does not carry region
tags, for example an emulated network interface, does not carry the request either, and
:ned:`TcpGenericServerApp` then stops with an error.
