# Overlapping terrestrial service areas

A vessel holds the selected shore while it remains within that shore's last decoded overlap with another applicable shore. It can select an eligible predecessor from the same shore. If there is no eligible version, the vessel suspends terrestrial data access until the shore returns or the vessel leaves the overlap. The bulletin receivers keep monitoring throughout.

```mermaid
flowchart LR
    A["Western shore only"] --> B["Overlap, retain western shore"]
    B --> C["Western bulletin expires, suspend access"]
    C --> D["Leave overlap, select eastern shore"]
```

Both fixtures send actual grants from two shore stations. The western station uses ASC positions 9–11 and data lanes 1–2. The eastern station uses ASC positions 12–14 and data lanes 3–5. Their BBSC transmissions start at distinct frames. Ships enter from opposite directions and use their entry shore's assigned resources in the overlap.

`M20922VdeTerOverlappingTbb` also expires the western bulletin, verifies the absence of vessel RF during suspension, and delivers a short message to the eastern shore after departure. The same-shore predecessor and foreign MAC settings variants remain unverified here.
