// SPDX-License-Identifier: LGPL-3.0-or-later

import inet.common.TagBase;

namespace inet::physicallayer;

// Logical blocks without an in-band link identifier carry this request to the radio.
class VdesModeReq extends TagBase
{
    uint8_t linkId;
}
