// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_ASMPROTOCOLPRINTER_H
#define __INET_ASMPROTOCOLPRINTER_H

#include "inet/common/packet/printer/ProtocolPrinter.h"

namespace inet::vdes::asm_ {

class INET_API AsmProtocolPrinter : public ProtocolPrinter
{
  public:
    virtual void print(const Ptr<const Chunk>& chunk, const Protocol *protocol, const cMessagePrinter::Options *options, Context& context) const override;
};

} // namespace inet::vdes::asm_

#endif
