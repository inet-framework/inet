# JANUS baseline format and packet inspection

Plan and commit: [JANUS plan C3](../../../plan/pending/janus.md#c3--baseline-packet-format-and-inspection). Tests: [JanusBaselineFormat.test](JanusBaselineFormat.test), [format unit test](../../unit/JanusBaselineFormat_1.test), and [interval test](../../unit/JanusIntervals_1.test).

ANEP-87 Table I allocates 64 bits and §2.1.2 defines the CRC covering the first 56. This commit adds the logical packet representation. The protocol case gives the registered serializer and dissector an eight-byte vector independent of the model, checks the parsed fields and schedule flag, and verifies that the standard packet filter and printer can inspect it. The unit test covers a corrupt CRC and the field-width boundary.

The independent JANUS reference toolkit 3.0.5 produced the bytes `3201020000000026` at revision `f9f63a3831fe4feb5ac28fbbb2d2ff127f2b5415`. All 256 lookups agreed with the printed values in Annex B and Annex C. The digest checked by the unit test comes from those outputs, using seconds scaled by 10⁸, rounded to integers and serialized as eight big-endian bytes per entry. [Reference source](https://github.com/janus-uw/reference/tree/f9f63a3831fe4feb5ac28fbbb2d2ff127f2b5415) · [ANEP-87 Table I and §2.1.2](https://jedi-sec.us/downloads/MISC_PDF/ANEP-87%20EDA%20V1%20E.pdf#page=17)

The toolkit's C source is distributed under GPL-3.0. The comparison builds it in a temporary directory and records only the resulting wire bytes and interval digest in INET. The test stops at logical packet inspection. Radio and medium behavior are verified by later commits. [Toolkit license](https://github.com/janus-uw/reference/blob/f9f63a3831fe4feb5ac28fbbb2d2ff127f2b5415/c/COPYING) · [Reference vectors](reference-vectors.json)

## Reproduce the comparison

Run from the INET root on Linux with Git, a C compiler and GNU-compatible linker, Poppler `pdftotext`, and Python 3. Set `ANEP87_PDF` to the path of the permitted copy identified in the [standards map](../../../doc/project/evidence/protocol/janus/standards.md). The commands verify the PDF hash, build a standalone packet driver, compare every lookup to the printed tables on physical pages 33 and 35, and verify the checked-in bytes and digest.

```sh
set -eu
oracle=$(mktemp -d)
git clone --quiet https://github.com/janus-uw/reference.git "$oracle/reference"
git -C "$oracle/reference" checkout --quiet --detach f9f63a3831fe4feb5ac28fbbb2d2ff127f2b5415
mkdir -p "$oracle/config/janus"
touch "$oracle/config/janus/config.h"
cat > "$oracle/packet-oracle.c" <<'C'
#include <stdio.h>
#include <janus/packet.h>

int main(void)
{
    janus_packet_t packet = janus_packet_new(0);
    janus_packet_set_version(packet, 3);
    janus_packet_set_mobility(packet, 0);
    janus_packet_set_tx_rx(packet, 1);
    janus_packet_set_forward(packet, 0);
    janus_packet_set_class_id(packet, 1);
    janus_packet_set_app_type(packet, 0);
    if (janus_packet_set_application_data(packet, 0x200000000ULL))
        return 2;
    janus_packet_set_crc(packet);
    const janus_uint8_t *bytes = janus_packet_get_bytes(packet);
    for (int i = 0; i < 8; ++i)
        printf("%02x", (unsigned)bytes[i]);
    putchar('\n');

    for (int mode = 0; mode < 2; ++mode) {
        for (int index = 0; index < 128; ++index) {
            // Version 3, schedule and Tx/Rx enabled, class 1, interval in the top ADB bits.
            janus_uint8_t fields[8] = {0x36, 1, (mode << 1) | (index >> 6), (index & 63) << 2};
            janus_packet_set_bytes(packet, fields);
            janus_uint8_t decodedMode;
            double seconds = janus_packet_get_tx_interval(packet, &decodedMode);
            if (decodedMode != mode)
                return 3;
            printf("%d %d %.8f\n", mode, index, seconds);
        }
    }
    janus_packet_free(packet);
}
C
source_dir="$oracle/reference/c/src/c"
cc -std=gnu11 -ffunction-sections -fdata-sections -I"$oracle/config" -I"$source_dir" \
    "$oracle/packet-oracle.c" "$source_dir/janus/packet.c" "$source_dir/janus/crc.c" \
    "$source_dir/janus/codec/fields.c" "$source_dir/janus/codec/codecs.c" \
    "$source_dir/janus/codec/plugin.c" -Wl,--gc-sections -ldl -o "$oracle/packet-oracle"
LC_ALL=C "$oracle/packet-oracle" > "$oracle/oracle-output.tsv"

python3 - "$ANEP87_PDF" "$oracle/oracle-output.tsv" <<'PY'
import hashlib
import json
from pathlib import Path
import re
import subprocess
import sys
import zlib

pdf, output = map(Path, sys.argv[1:])
assert hashlib.sha256(pdf.read_bytes()).hexdigest() == \
    "df846a438cb21211ca2fa5beb63cf67ebf38c45920477a46cff9f9d05cd536fb"
vectors = json.loads(Path("tests/protocol/janus/reference-vectors.json").read_text())
baseline, *lookups = output.read_text().splitlines()
assert baseline == vectors["baseline"]["bytesHex"]
assert len(lookups) == 256
encoded = bytearray()
for mode, page in enumerate((33, 35)):
    extracted = subprocess.check_output(
        ["pdftotext", "-layout", "-f", str(page), "-l", str(page), pdf, "-"], text=True)
    pairs = re.findall(r"(?<![\d.])(\d+)\s+(\d+\.\d{8})(?!\d)", extracted)
    printed = {int(index): seconds for index, seconds in pairs}
    assert len(pairs) == 128 and set(printed) == set(range(128))
    for index in range(128):
        seconds = printed[index]
        assert lookups[mode * 128 + index].split() == [str(mode), str(index), seconds]
        encoded.extend(int(seconds.replace(".", "")).to_bytes(8, "big"))
digest = f"{zlib.crc32(encoded):08x}"
assert digest == vectors["intervals"]["crc32IsoHdlc"]
print(f"Baseline {baseline}. All {len(lookups)} printed intervals match. CRC-32 {digest}.")
PY
```
