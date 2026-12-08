# RATDMA candidate retention and reuse

A2-3.3.4.2.1 calls for replenishment when the remaining candidates plus
probability rejections fall below four. A2-4.4.1 calls for a one-frame
exclusion after intentional reuse.

The [cycle test](M13716AisRatdmaState.test) checks the count and probability
after rejection, loss and replenishment. The
[radio fixture](M13716AisRatdmaCandidateMaintenance.test) runs three seed-1
shore variants with decoded ITDMA announcements and real radio submissions.

| Variant | Original source | Expected with the correction |
|---|---|---|
| Candidate retention | Rejects 4951. Adds 4955 when reevaluating at 4952 and sends at 4955. | The original free candidates remain. Sends in 4952–4954. |
| Reuse expiry | Sends at 4951 by reusing the reserved slot. Offers both 7200 and 7201 when planning again at 7197. | Offers only 7201, exactly one frame after the first reuse. |
| Candidate loss | Reconstructs candidates at the attempt. | A decoded announcement supersedes 4954 after the first rejection. Add the reusable slot 4953 and move the next attempt there. |

This fixture covers one-slot commitment and the expiry boundary. The
probability progression in the cycle test uses INET's preserved
post-removal denominator.
