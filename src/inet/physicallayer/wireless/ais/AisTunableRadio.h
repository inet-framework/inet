// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_AISTUNABLERADIO_H
#define __INET_AISTUNABLERADIO_H

#include "inet/physicallayer/wireless/common/radio/packetlevel/Radio.h"

namespace inet::physicallayer {

class INET_API AisTunableRadio : public Radio
{
  public:
    void tune(Hz frequency);
};

} // namespace inet::physicallayer

#endif
