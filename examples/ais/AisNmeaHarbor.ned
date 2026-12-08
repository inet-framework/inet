// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.examples.ais;

import inet.applications.ais.AisNmeaRecorder;

network AisNmeaHarbor extends AisHarbor
{
    submodules:
        recorder: AisNmeaRecorder;
}
