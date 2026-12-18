//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

import inet.common.TagBase;

namespace inet;

//
// Request tag an application attaches to a TCP_C_SEND data packet
// (MSG_ZEROCOPY) to ask for a completion notification when TCP is done with
// the data of this SEND. TCP assigns IDs itself, sequentially
// per connection starting at 0 for the first zerocopy-marked SEND -- mirroring
// Linux's own SO_ZEROCOPY id assignment (see setsockopt(2)/SO_EE_ORIGIN_
// ZEROCOPY), so the app can predict the id of its own Nth zerocopy SEND
// without TCP needing to echo it back synchronously.
//
// INET has no real zero-copy data path (packet payloads are always plain C++
// objects, not user-space memory pages TCP could avoid copying) -- this
// models only the completion-notification CONTRACT Linux's MSG_ZEROCOPY
// exposes to the app (see ~TcpZerocopyCompletionInfo, TCP_I_ZEROCOPY_
// COMPLETION), not a literal zero-copy send path. So TCP completes as Linux
// does on a device that copies the data: at the end of the SEND, also when the
// congestion window or the receive window holds the data back (without
// NETIF_F_SG, tcp_sendmsg_locked() sets zerocopy = 0, and net_zcopy_put() ends
// the send call), but data on a Fast Open SYN when an ACK covers it, because
// Linux attaches the reference to the buffer of the SYN data (skb_zcopy_set()).
// On a device with NETIF_F_SG, Linux completes only when the acknowledged data
// is freed; INET does not model that case.
//
// @see ~TcpSocket::sendZerocopy
//
class TcpSendZerocopyReq extends TagBase
{
}
