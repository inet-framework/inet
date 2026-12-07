# AIS payload encoding

C1 adds terrestrial AIS payload codecs. The starting checkout had no AIS
serializer or payload dispatch. The test starts with logical bytes packed
from the Annex 7 field layouts and supplies them to the production decoder
and packet filter. It checks the supported message identifiers, both Message 22
variants, both Message 24 parts and the Message 16 and 20 group lengths.
It reconstructs each serialized payload after invalidating the cached encoding.
Signed position, truncated payloads and unknown identifiers have explicit controls.

[Payload vectors](M13716AisPayloadEncoding.test)
