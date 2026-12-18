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
// does on a device that copies the data: at the end of the SEND, when its data
// is in the send buffer, also when the congestion window or the receive window
// holds the data back. Linux copies the data without NETIF_F_SG
// (tcp_sendmsg_locked() sets zerocopy = 0) and completes the notification at
// the end of the send call (net_zcopy_put()). On a device with NETIF_F_SG,
// Linux completes only when the acknowledged data is freed; INET does not
// model that case.
//
// @see ~TcpSocket::sendZerocopy
//
class TcpSendZerocopyReq extends TagBase
{
}
