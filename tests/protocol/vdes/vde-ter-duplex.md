# Controlled terrestrial duplex

The configured duplex board advertises two 100 kHz physical channels. It encodes the Figures 27 and 28 lower and upper logical-channel maps with distinct SI, quota, and mobile-transmit flags for each leg. The original controlled simplex board retains its lower-leg encoding and behavior.

| Exchange | Data or initial request | Reply |
|---|---|---|
| Ship to shore | Lower RAC and DC | Upper ASC grant and upper DSCH ACK or renewal |
| Shore to ship | Upper ASC announcement and DC | Lower DSCH ACK |
| Shore short data | Upper ASC | Lower RAC short ACK |
| Ship short data to shore | Lower RAC | Upper ASC short ACK |
| Direct ship short data | Upper RAC | Upper RAC short ACK |

This mapping follows M.2092-2 A1-2.2 and A4-4.17, with the paired DC and DSCH using opposite legs and the same TDMA channel number. A ship listens on both fixed data chains with the advertised duplex board. The actual center frequencies are 157.2375 and 161.8375 MHz. Their equal-width scalar bands are disjoint. The shore equipment remains subject to local single-transmitter admission and the configured co-site receive policy.

`M20922VdeTerDuplexMapping.test` checks the decoded two-channel board and independently calculates the paired logical-channel numbers from observed RF. `M20922VdeTerDuplexTransfer.test` exercises both directions and a wrong-leg short ACK. `M20922VdeTerDuplexCoexistence.test` exercises AIS and ASM traffic and overlapping RF on both data legs in a controlled exchange.
