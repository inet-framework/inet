//
// Copyright (C) 2004 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


package inet.test.moduletest.lib;

import inet.applications.contract.IApp;

//
// \TCP client application for testing the TCP model.
//
simple TcpTestClient like IApp
{
    parameters:
        string localAddress;
        int localPort;
        bool active;
        bool fork = default(false); // passive open: true = listen() (a new connection for each SYN), false = listenOnce(); with true, the SENDs of sendScript (or tSend and sendBytes) go on the first connection that the listener forks, after its TCP_I_ESTABLISHED (a SEND before it stops the simulation), so its indications, such as TCP_I_SEND_MSG, show with logIndications
        string connectAddress;
        int connectPort;
        string dataTransferMode @enum("bytecount","object","bytestream") = default("bytecount"); // the payload of each SEND: "bytecount" a ByteCountChunk (no content); "bytestream" a BytesChunk whose byte at stream offset k is a fixed function of k (TcpTestClient::getContentByte()), for checkContent of the receiver; "object" is not supported (TCP delivers a byte stream)
        bool checkContent = default(false); // compare each received byte with the content that a sender in the mode "bytestream" gives to its stream offset, for each connection; finish() then prints "checked the content of N bytes, M wrong" (RFC 9293 section 2.2: "a reliable, in-order, byte-stream service")
        double tOpen @unit(s);
        double tSend @unit(s);
        int sendBytes @unit(B);
        string sendScript; // "time bytes [flag]; ..." -- the SENDs of the first connection (with fork=true, of the first connection that the listener forks); the flag "more" gives the SEND MSG_MORE (TcpSendMoreReq), the flag "eor" gives it MSG_EOR (TcpSendEorReq)
        double tClose @unit(s);
        double tAbort @unit(s) = default(-1s); // when the first connection aborts (TcpSocket::abort()); a negative value: never
        bool autoRead = default(true); // when false, the app reads received data only by the READ commands of readScript (fills the receive buffer -> zero window)
        bool owned = default(true); // false: tell TCP that the application does not own the connection, as a Linux connection that waits for accept() (TcpSocket::setOwned())
        int socketAdvertisedWindow = default(-1); // the advertised window of the first connection, in bytes (TcpSocket::setAdvertisedWindow()); -1: the parameters of the Tcp module
        int socketReceiveBufferSize = default(-1); // the receive buffer of the first connection, in bytes (TcpSocket::setReceiveBufferSize()); -1: the parameter of the Tcp module
        int socketSynRetries = default(-1); // the SYN retries of the first connection (TcpSocket::setSynRetries()); -1: the parameter of the Tcp module
        string tcpAlgorithmClass = default(""); // the algorithm that the open command of the first connection chooses (TcpSocket::setTCPAlgorithmClass(), as TCP_CONGESTION before connect() or listen()); "": the tcpAlgorithmClass parameter of the Tcp module
        string tcpParScript = default(""); // "time name value; ..." -- at each time, set a parameter of the Tcp module of this application, as a harness that changes a sysctl; the parameter must be @mutable
        string rcvBufScript = default(""); // "time bytes; ..." -- at each time, set the receive buffer of the first connection (TcpSocket::setReceiveBufferSize(), SO_RCVBUF on an open connection)
        string synRetriesScript = default(""); // "time value; ..." -- at each time, set the SYN retries of the first connection (TcpSocket::setSynRetries(), TCP_SYNCNT on an open socket)
        string corkScript = default(""); // "time 1; time 0; ..." -- at each time, turn TCP_CORK on (1) or off (0) for the first connection (TcpSocket::setCork()), also before its open
        string maxSegScript = default(""); // "time value; ..." -- at each time, set TCP_MAXSEG of the first connection (TcpSocket::setMaxSeg()), also before its open
        string notsentLowatScript = default(""); // "time value; ..." -- at each time, set TCP_NOTSENT_LOWAT of the first connection (TcpSocket::setNotsentLowat())
        string pathMtuScript = default(""); // "time value; ..." -- at each time, set the route MTU of the first connection (TcpSocket::setPathMtu(), as ip route change), also before its open
        string noDelayScript = default(""); // "time 1; time 0; ..." -- at each time, turn TCP_NODELAY on (1) or off (0) for the first connection (TcpSocket::setNoDelay()), also before its open
        string keepAliveScript = default(""); // "time 1; time 0; ..." -- at each time, turn keepalive on (1) or off (0) for the first connection (TcpSocket::setKeepAlive()), also before its open
        string writerBlockedScript = default(""); // "time 1; time 0; ..." -- at each time, tell TCP that the application writer is blocked on the send buffer (1) or not (0) (TcpSocket::setWriterBlocked())
        int notsentLowat = default(-1); // the TCP_NOTSENT_LOWAT of the first connection, in bytes (TcpSocket::setNotsentLowat()), sent after its open; -1: none
        bool timestamping = default(false); // ask TCP for the time of the delivery of the data (SO_TIMESTAMPING, TcpSocket::setTimestamping()), which logIndications logs
        bool zerocopy = default(false); // the SENDs of the first connection ask for a completion (MSG_ZEROCOPY, TcpSocket::sendZerocopy()), which logIndications logs
        string readScript = default(""); // with autoRead=false: "time bytes; time bytes; ..." -- at each time, issue a READ of at most that many bytes
        string statusRequestScript = default(""); // comma-separated list of times ("1.5,3.0") at which to issue a TCP_C_STATUS query on the socket; the reply is logged as a block of "STATUS:" lines, which ends with the line "STATUS: state=..."
        bool logIndications = default(false); // log each indication of TCP (with the number of bytes of its data) in the "testing" category
        bool logSocketStatus = default(false); // give the first socket a callback that logs "<name>: the socket got the STATUS reply, state=<state>" in the "testing" category when the socket passes a STATUS reply to it (TcpSocket::processMessage(), only for a reply whose SocketInd tag names the socket); for each other indication the callback does what the socket does without a callback
        bool logData = default(false); // log the first bytes (at most 8) of each data packet that arrives, as "received data: ..."
        bool fastOpen = default(false); // active open: request TCP Fast Open (RFC 7413) for the connection
        double tOpen2 @unit(s) = default(-1s); // the open of a second connection of this application (and Tcp module), for example to use the Fast Open cookie that the first connection got; -1s: no second connection
        string connectAddress2 = default(""); // the address of the server of the second connection; "": connectAddress
        int connectPort2 = default(-1); // the port of the server of the second connection; -1: connectPort
        bool active2 = default(false); // the second connection: active open (to connectAddress:connectPort), or passive open (listenOnce())
        int localPort2 = default(-1); // the local port of the second connection
        double tSend2 @unit(s) = default(-1s); // the time of the SEND of the second connection
        int sendBytes2 @unit(B) = default(0B); // the number of bytes of the SEND of the second connection; 0B: no SEND
        bool fastOpen2 = default(false); // the second connection: request TCP Fast Open
        double tOpen3 @unit(s) = default(-1s); // a third connection, as the second one
        string connectAddress3 = default(""); // the address of the server of the third connection; "": connectAddress
        int connectPort3 = default(-1); // the port of the server of the third connection; -1: connectPort
        bool active3 = default(false);
        int localPort3 = default(-1);
        double tSend3 @unit(s) = default(-1s);
        int sendBytes3 @unit(B) = default(0B);
        bool fastOpen3 = default(false);
        double tOpen4 @unit(s) = default(-1s); // a fourth connection, as the second one
        string connectAddress4 = default(""); // the address of the server of the fourth connection; "": connectAddress
        int connectPort4 = default(-1); // the port of the server of the fourth connection; -1: connectPort
        bool active4 = default(false);
        int localPort4 = default(-1);
        double tSend4 @unit(s) = default(-1s);
        int sendBytes4 @unit(B) = default(0B);
        bool fastOpen4 = default(false);
        @display("i=block/app");
    gates:
        input socketIn;
        output socketOut;
}

