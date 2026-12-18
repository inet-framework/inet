# Implementation plan: terrain elevation model and terrain-aware path loss

Checkout and revision: the plan was prepared on `/home/andras/projects/Simu5G-fork/inet-git`, branch `master`, HEAD `c3f0cce368c7869a51e19a3400a77a9eecd254ae`. That working tree has many local modifications (CI workflows, IEEE 802.11 tests and documents, some model sources), but none under `src/inet/environment`, `src/inet/physicallayer/wireless/common`, `src/inet/common/geometry`, `doc/src/users-guide/ch-environment.rst` or `doc/src/users-guide/ch-transmission-medium.rst`, which are the paths this plan changes. The implementation is on the branch `topic/terrain-radio-propagation`, created from that HEAD in the separate worktree `/home/andras/projects/Simu5G-fork/inet-terrain`, so it does not contain those local modifications.

Plan revision: 11, 2026-12-18. Revision 11 changes the subjects of C4 to C9 to the prefix `pathloss`. The classification gate ([CR-TAG-SUBJECT](../../doc/project/rule/classification.md#cr-tag-subject)) accepts as the prefix only segments of the scope of the `Change:` trailer, or the group, and each of these commits changes more than one class of that subsystem, so the scope `src.physicallayer.pathloss` of the trailers is right and the class name moves into the topic. Revision 10, 2026-12-17: Revision 10 records the maintainer's decisions on D19 to D21 and on U5, and the change of the README of the example for U5 (section 9.8). Revision 9, 2026-12-17: Revision 9 records the implementation of C11 and C12 in section 9.7. Revision 8, 2026-12-17: Revision 8 adds the coverage query of the ground, and NaN results of the projection and normal queries where a ground has no data (section 4.7, D17 to D21, C11 and C12). The maintainer decided both for the terrain visualizer, which has its own plan, [terrain-visualizer.md](terrain-visualizer.md). Revision 7, 2026-12-15: Revision 7 records the resolution of U7, which the maintainer asked for: a profile now samples each grid that it passes through at the lines of that grid. Revision 6, 2026-12-15: Revision 6 records the maintainer's decision on D9, after the check of the Bullington model against a local copy of the recommendation. Revision 5, 2026-12-15: Revision 5 records the maintainer's approval of the profile sampling of revision 4 and the decisions on U4, U5 and U6, and corrects the description of U7. Revision 4, 2026-12-15: Revision 4 records the implementation of C1 to C10 in section 9: where the code differs from the text of revision 3, what the checks gave, and what remains for the maintainer. It changes one design statement, the sampling of a profile in section 4.3, for the reason that section 9.1 gives; the maintainer approved that change afterwards (revision 5). Earlier revisions: Revision 2 recorded the check of the ITU-R P.526 formulas against the recommendation (section 4.6), which resolved assumption U1, corrected the reasons of D9 to D11, and added D16. Revision 3 records the maintainer's decision on D14 and the approval.

Approval: the maintainer (Andras Varga) approved revision 2 with the decision of D14 on 2026-12-15, in the design discussion, with the instruction to implement the plan in a topic branch in a separate worktree. The approval covers the commit series C1 to C10, the decisions D7 to D16 as section 4.1 states them, and the breaking change of the `IGround` contract. The note of D9, that the correction term of the Bullington model should be confirmed knowingly, was presented before the approval and received no separate answer; it is listed again in section 8. The approval does not cover new fingerprint entries for the example (U4). It is an approval of revision 3. On 2026-12-15, after the implementation, the maintainer approved the profile sampling of revision 4 ("grid-line sampling approved"), in the review of the open items of section 9.4. On 2026-12-17 the maintainer decided the name `getCoverage()`, the rectangle with infinite coordinates for a ground without bounds, and the NaN results of `computeGroundProjection()` and `computeGroundNormal()` where a ground has no data (D17, D18), and asked for revision 8 to be written and implemented (C11, C12). On 2026-12-17, in a walkthrough of the open decisions, the maintainer confirmed D19 to D21 as proposed, and decided U5: the terrain data stays, and its licence statement is checked against an official source and made exact (revision 10).

## 1. Problem and intended behavior

INET cannot model the effect of terrain on radio propagation. Consider two radios 10 km apart on the two sides of a 300 m ridge. Every path loss model in INET computes the loss from the distance, and at most from the heights of the two antennas above the ground, so the two radios hear each other as if the ridge were not there. The users guide names this exact case as the purpose of the ground model ("vehicles on the opposite sides of a mountain cannot directly communicate with each other", [ch-environment.rst](../../doc/src/users-guide/ch-environment.rst), section "Ground Models"), but no model implements it.

Two things are missing. First, INET has no terrain data that works in an ordinary simulation: the only non-flat ground, `OsgEarthGround`, needs osgEarth and the OSG visualizer, so it cannot run in Cmdenv, and neither the local OMNeT++ build nor the CI builds it. Second, no path loss model asks the ground what lies between the transmitter and the receiver.

After this change, a user loads a terrain elevation grid from freely available data (an SRTM `.hgt` tile or an ESRI ASCII grid) into the physical environment, and selects one of several path loss models that account for the terrain between the two radios. In the scenario above, the simplest model reports no signal because the ridge blocks the line of sight, and the knife-edge diffraction models report the free-space loss plus a diffraction loss that depends on the frequency and on how far the ridge rises above the line between the antennas. The models form a ladder of detail, from a line-of-sight test to three multiple knife-edge methods, so that a study chooses its own trade between accuracy and cost ([AR-MOD-FIDELITY](../../doc/project/rule/architecture.md#ar-mod-fidelity)).

## 2. Current implementation and evidence

**The ground.** The contract [IGround.h](../../src/inet/environment/contract/IGround.h) has two point queries: `computeGroundProjection()` returns the point of the ground under a position, and `computeGroundNormal()` returns the surface normal there. Two modules implement it. [FlatGround](../../src/inet/environment/ground/FlatGround.cc) is a horizontal plane at a configured elevation. [OsgEarthGround](../../src/inet/environment/ground/OsgEarthGround.cc) asks an osgEarth map, and the whole class is compiled only under `WITH_OSGEARTH`. The local OMNeT++ has `WITH_OSGEARTH = no` (`../omnetpp-6.5.0/Makefile.inc` line 19) and so does the CI (`_scripts/github/configure-omnetpp.sh` line 25), so this class is never compiled in either place. The ground is the optional `ground` submodule of [PhysicalEnvironment](../../src/inet/environment/common/PhysicalEnvironment.ned) (line 174), and `getGround()` returns null when it is absent ([PhysicalEnvironment.cc](../../src/inet/environment/common/PhysicalEnvironment.cc) line 48). A note of earlier ideas, [environment/ground/__TODO](../../src/inet/environment/ground/__TODO), already proposes a ground loaded from a height field and the ground as a radio obstacle.

**The consumers of the ground.** Only two production components call the ground. [TwoRayGroundReflection](../../src/inet/physicallayer/wireless/common/pathloss/TwoRayGroundReflection.cc) (lines 59-60) uses the projection to get the height of each antenna above the ground. `VehicleMobility` uses the projection and the normal to keep a vehicle on the surface. `TwoRayInterference` assumes a flat ground and does not call it. Four configurations select `FlatGround` (`examples/mobility/omnetpp.ini`, `showcases/wireless/errorrate`, `showcases/wireless/pathloss`, `tutorials/wireless`); none selects `OsgEarthGround`, and no test configures a ground at all.

**The path loss contract.** The medium analog model multiplies the path loss and the obstacle loss ([ScalarMediumAnalogModel.cc](../../src/inet/physicallayer/wireless/common/analogmodel/scalar/ScalarMediumAnalogModel.cc) lines 55-59). The path loss contract [IPathLoss.h](../../src/inet/physicallayer/wireless/common/contract/packetlevel/IPathLoss.h) is built for models whose geometry is expensive: the medium calls `computeReceptionPathLoss()` once for each reception, and the returned [IReceptionPathLoss](../../src/inet/physicallayer/wireless/common/contract/packetlevel/IReceptionPathLoss.h) object is then evaluated at one or more frequencies. `TwoRayGroundReflection` shows the pattern: it extends `FreeSpacePathLoss`, resolves the two antenna heights in `computeReceptionPathLoss()`, and its nested `ReceptionPathLoss` class applies the frequency. The obstacle loss contract, in contrast, is one stateless call for each frequency and pair of positions, and the medium has one slot for it. The contract also has two distance-only queries: `computeRange()`, which the medium limit cache uses as the largest distance at which a signal can matter ([MediumLimitCache.cc](../../src/inet/physicallayer/wireless/common/medium/MediumLimitCache.cc) line 187), and `computeDistancePathLoss()`, which the medium visualizer uses for power density maps and which may return NaN "if the model cannot tell the loss from the distance alone".

**Coordinates.** A scene is Cartesian. A geographic coordinate system module converts between scene positions and latitude, longitude and altitude ([GeographicCoordinateSystem.cc](../../src/inet/common/geometry/common/GeographicCoordinateSystem.cc)). Three implementations build without osgEarth: `SimpleGeographicCoordinateSystem` (a flat map: the scene plane is the map), `Wgs84AnchoredGeographicCoordinateSystem` (the scene is a tangent plane at an anchor point, so the ground curves away from the scene plane), and `Wgs84EcefGeographicCoordinateSystem` (the scene origin is the centre of the Earth). [Wgs84.h](../../src/inet/common/geometry/common/Wgs84.h) already supplies `MEAN_RADIUS`, `greatCircleDistance()` and `interpolateGreatCircle()`.

**Measured cost of terrain lookups.** A standalone benchmark, [lookup-benchmark.cc](../evidence/terrain-radio-propagation/lookup-benchmark.cc), compared two ways to store a 1 arc-second tile: in its native latitude/longitude grid, or resampled into a grid aligned with the scene. It copies the conversion formulas of `Wgs84.cc`; it is not INET code and answers only this question. Compiled with `g++ -O2` and run once on the development machine, it gave about 3.3 µs for a 334-sample profile on the resampled grid and about 3.0 µs on the native grid when only the two end points go through the coordinate conversion. Converting every sample through the anchored coordinate system took 31.7 µs. The conclusion that the plan uses is narrow: the native grid costs nothing extra provided the ground itself walks the path in grid coordinates, and a helper outside the ground that asks for one point at a time would be ten times slower under the anchored system.

## 3. Scope and acceptance criteria

**Required work.**

1. The ground contract gains a query for the terrain profile between two positions, and both existing grounds implement it.
2. A new ground module holds elevation grids in their native latitude/longitude layout, loaded from SRTM `.hgt` and ESRI ASCII grid files.
3. Five path loss models use the profile: a line-of-sight test, the single knife-edge model, and the Bullington, Epstein-Peterson and Deygout multiple knife-edge methods.
4. Tests, user documentation and release notes for each of the above, and one example with a small real-world elevation grid.

**Acceptance criteria.** Each is observable through a test named in section 6.

- A1. For a grid given in a file, the ground returns the bilinear interpolation of the four surrounding samples at any covered position, and reports an error for a position that no grid covers and for a missing-data sample.
- A2. The profile between two positions holds samples in order of distance along the ground, with the terrain elevation at each, and the heights of the two end positions above the ground.
- A3. Over `FlatGround`, each of the four diffraction models gives the same received power as `FreeSpacePathLoss` when both antennas are high enough that the line of sight clears the ground by more than the first Fresnel zone, and the line-of-sight model gives the free-space power whenever both antennas are above the ground.
- A4. With one ridge between the radios, the single knife-edge model gives the free-space power reduced by the knife-edge loss J(ν) of ITU-R P.526 for the Fresnel parameter ν computed by hand from the geometry.
- A5. With one ridge, the three multiple knife-edge methods agree with the single knife-edge model, except for the documented correction term of the Bullington method (decision D9). With two ridges, each method gives the value that its published definition gives for that geometry.
- A6. The line-of-sight model gives the free-space power when no terrain rises above the line between the antennas, and no signal otherwise.
- A7. The diffraction loss of one reception differs between two frequencies as J(ν) requires, with ν proportional to the square root of the frequency.
- A8. A terrain model reports a clear error when the physical environment has no ground, and when an antenna is below the terrain.
- A9. No existing simulation changes: the fingerprints of the configurations that select `FlatGround` do not move.

**Preserved conditions.** The `IPathLoss` contract does not change. `computeRange()` of the new models remains a valid upper bound, so the medium limit cache does not drop a reception that matters. `FlatGround` keeps its existing results for its two existing queries.

**Out of scope, as follow-up work.** Each is independent of this plan and none is needed for the criteria above.

- F1. Placing a node at a height above the terrain. Mobility models take an absolute z coordinate or altitude, and only `VehicleMobility` knows the ground. Until this exists, a user computes the altitude of each node by hand; criterion A8 turns the likely mistake into an error message.
- F2. Showing the terrain in Qtenv.
- F3. The delta-Bullington method of ITU-R P.526, which adds diffraction over the spherical Earth.
- F4. Full terrain models: Longley-Rice (ITM) and ITU-R P.1812.
- F5. Elevation grids in scene metres without a coordinate system, and procedural grounds.
- F6. A cache of profiles for pairs of stationary radios.
- F7. More file formats (ESRI binary grids, DTED).
- F8. A showcase with a documentation page.
- F9. Interaction between terrain and physical objects such as buildings. The terrain loss and the obstacle loss stay independent factors that multiply (settled, D4).

## 4. Proposed design and reasons

The design has three parts with one direction of dependency: the path loss models ask the ground for a terrain profile, and the ground reads its elevation grids. Nothing depends on the path loss models.

```mermaid
flowchart LR
    M["Terrain path loss models<br/>(pathloss)"] -- "computeTerrainProfile(start, end)" --> G["IGround<br/>(environment contract)"]
    G --> F["FlatGround"]
    G --> O["OsgEarthGround"]
    G --> E["ElevationMapGround"]
    E --> R["ElevationGrid + file readers"]
    E -- "scene position to latitude/longitude" --> C["IGeographicCoordinateSystem"]
```

### 4.1 Decisions

"Settled" marks a decision that the maintainer made in the design discussion. "Proposed" marks a decision that this plan makes and that the approval of the plan would settle.

| | Decision | Status | Reason |
| --- | --- | --- | --- |
| D1 | The terrain is a new implementation of `IGround`, in the physical environment. | settled | The ground is the existing owner of the terrain surface, and the existing consumers already find it there. |
| D2 | The terrain models are `IPathLoss` models, with free space as the base loss. They are not `IObstacleLoss` models. | settled | The per-reception object of `IPathLoss` lets a model extract the profile once and evaluate several frequencies cheaply; the obstacle loss call would extract it for each frequency. The later full terrain models (F4) give a total loss and can only be path loss models. The single obstacle loss slot stays free for buildings. The cost: a knife-edge model cannot be combined with another base path loss model. |
| D3 | The profile query is a method of `IGround`, not a separate interface and not a helper outside the ground. | settled | A path loss model needs no cast, and a terrain model over `FlatGround` is a valid configuration that serves as a check. A ground without terrain data of its own reports an error (D14). A helper that calls `computeGroundProjection()` for each sample would force a coordinate conversion for each sample (section 2, the benchmark). |
| D4 | Terrain loss and obstacle loss stay independent factors. | settled | The smallest design; to be revisited only if a study needs the interaction (F9). |
| D5 | Supported files: SRTM `.hgt` and ESRI ASCII grid. | settled | Both need no library. `.hgt` is the most widely distributed free elevation format; `gdal_translate -of AAIGrid` converts any other source to an ASCII grid. |
| D6 | The ground keeps each grid in its native latitude/longitude layout; it does not resample into a scene-aligned grid. | settled | Same lookup cost (section 2). It works under every coordinate system, including the Earth-centred one where a scene-aligned plane has no meaning. It keeps the data unchanged; resampling interpolates twice and lowers ridge tops, which diffraction depends on. |
| D7 | A profile holds distances along the ground and elevations above the reference surface of the ground, plus the radius of that reference surface. It does not hold scene coordinates. | proposed | Diffraction models bend the path by an effective Earth radius (typically 4/3 of the real one) to account for atmospheric refraction. That needs the terrain relative to the Earth's surface, with the curvature applied by the model. Under the anchored coordinate system, scene z already contains the real curvature, and a model would have to remove it first. The radius tells the model whether the reference surface is a sphere (a georeferenced grid: `wgs84::MEAN_RADIUS`) or a plane (`FlatGround`: infinity), so a flat ground stays exactly flat. |
| D8 | The path of a profile is the ground track of the straight scene line between the two positions. | proposed | This is the line that the rest of the medium uses, under every coordinate system. The ground converts points of the scene line to latitude/longitude at a fixed spacing of 1 km and steps linearly in latitude/longitude between them. For the 1 km spacing, the deviation from the exact track is of the order of centimetres at 45° latitude (d² tan(lat) / 8R); a unit test of C3 bounds it. A straight line in latitude/longitude over the whole path would deviate by about 50 m over 50 km. |
| D9 | The Bullington model is the Bullington model of ITU-R P.526-16 section 4.5.1, including its correction term (equation 57). | settled | That text defines the construction for both clear and obstructed paths, and the later delta-Bullington method (F3) builds on exactly this quantity. The correction term is large, and it applies to clear paths too: it adds [1 − exp(−L/6)]·(10 + 0.02·d) dB to a knife-edge loss of L dB on a path of d km, which is 6.4 dB for a grazing path (L = 6 dB) of 10 km. The original Bullington method has no such term. The maintainer should confirm this choice knowingly. Settled on 2026-12-15: the maintainer kept the term after the check of section 9.5. |
| D10 | The Deygout model takes at most three edges (the main edge and one on each side) and applies no empirical correction. | proposed | The unlimited recursion is known to overestimate the loss over many edges. The recommendation in force gives no correction that fits: its section 4.3 treats two edges only (with the correction T_c of equation 41 for a main and a secondary edge), and its section 4.4 treats several obstacles as cylinders. The documentation states the variant. |
| D11 | For a path with a clear line of sight, the single knife-edge, Epstein-Peterson and Deygout models give J(ν) of the terrain point with the largest ν. | proposed | The definitions of the Epstein-Peterson and Deygout methods start from obstructing edges and say nothing for a clear path. The rule is the one that section 4.5.1 of the recommendation uses for a clear path (equations 51 and 52), so the Bullington model agrees with the other three up to its correction term (D9). It keeps the models continuous when an edge starts to obstruct. J(ν) is 0 for ν ≤ −0.78, so a well-cleared path gives free space. |
| D12 | `computeRange()` of the new models is the free-space range; `computeDistancePathLoss()` returns NaN. | proposed | A diffraction loss is never a gain, so the free-space range is a valid upper bound for the medium limit cache. The loss cannot be told from the distance alone, and NaN is what the contract prescribes for that; `TwoRayInterference` already does the same. |
| D13 | A terrain model reports an error when an antenna is below the terrain at its own position. | proposed | The reachable failure: a node keeps the default z = 0 while the terrain under it is at 300 m, because no mobility model places nodes relative to the ground (F1). Without the error, the Fresnel parameter of the first sample divides by a zero distance, and the result is meaningless. |
| D14 | `OsgEarthGround` does not supply profiles: its `computeTerrainProfile()` reports a "not supported" error. | settled | Neither the local build nor the CI compiles this class (U3), so a real implementation could not be verified. `IGround` stays a pure interface: the maintainer asked about a default method body that throws, and [AR-ORG-CONTRACT-PURITY](../../doc/project/rule/architecture.md#ar-org-contract-purity) forbids a body in an interface, so the override that throws is in the one ground that needs it. The contract states that a ground may not support the query ([AR-ORG-CONTRACTS](../../doc/project/rule/architecture.md#ar-org-contracts)). |
| D15 | The terrain is linear between two consecutive samples of a profile, and a diffraction model inserts points so that no gap is longer than 1/100 of the path. | proposed | The models take terrain points as candidate edges. `FlatGround` describes its plane exactly with two samples, which would leave no candidate between the antennas, while the same flat terrain in a grid would supply hundreds; two low antennas would then get a grazing loss over one ground and none over the other. With the rule in the models, every ground is treated alike and no ground needs a spacing parameter for the benefit of one consumer. On a 30 m grid the rule only adds interpolated points on paths shorter than 3 km, and it never removes a sample. The recommendation warns of the same effect in section 4.5: its method "performs no interpolation between profile points", and a flat section given by only its first and last point "can lead to significant errors". |
| D16 | The Epstein-Peterson and Deygout models treat a run of consecutive profile points that the stretched string touches as one obstruction, with one knife edge where the string enters and leaves the run. | proposed | A rounded hilltop sampled every 30 m touches the string at several neighbouring points. Without this rule each of them counts as an edge, and the loss of one hill is added several times. The rule is the one of section 4.4 of the recommendation ("any group of string points which are consecutive profile samples ... should be treated as one obstruction"), which states it for sample spacings of 250 m or less. The single knife-edge and Bullington models are not affected, because they reduce the profile to one edge by construction. The exact position of the edge of a run (the intersection of the two string segments) is fixed in C8 and reused in C9. |
| D17 | `IGround` gains `getCoverage()`: the regions of the x-y plane of the scene outside which the ground has no data, as a list of polygons. A ground without bounds returns one rectangle with infinite coordinates. | settled (the name and the infinite rectangle); the list of polygons is proposed | A consumer that draws or samples the terrain must know where to look before it asks for points. With a query for one point only, it would have to probe an area that may be much larger than the data. One bounding box is not enough, because several files can form an L shape or leave a gap. The regions are polygons and not axis-aligned boxes, because a latitude/longitude rectangle is a curved quadrilateral in the scene of the anchored coordinate system. |
| D18 | `computeGroundProjection()` and `computeGroundNormal()` return a coordinate with NaN components where the ground has no data: outside the coverage, and at a missing sample inside it. | settled | A consumer that samples near the edge of the coverage cannot know on which side of the edge a rounding error puts a point. With an error, it would have to catch exceptions, and with `debug-on-errors` every such point would stop in the debugger. |
| D19 | `computeTerrainProfile()` keeps reporting an error where the path has no data. | settled | Its consumers, the path loss models, cannot compute a loss without the terrain, and a radio outside the data is a configuration error that should stop the simulation where it occurs. No consumer samples profiles near the edge of the data. Confirmed by the maintainer on 2026-12-17. |
| D20 | `VehicleMobility` and `TwoRayGroundReflection` report an error when the projection or the normal is NaN. | settled | Without the check, a NaN would become the position of a vehicle or the loss of a reception, and the simulation would continue with it. Confirmed by the maintainer on 2026-12-17. |
| D21 | `OsgEarthGround` returns the infinite rectangle as its coverage, and a NaN projection where its elevation query fails, in place of the position with its altitude unchanged. | settled | The class does not ask osgEarth for the extent of its data, and the infinite rectangle is a valid upper bound for it. The old result was a wrong point, marked with `// TODO throw cRuntimeError ?`. Neither change is compiled (U3). Confirmed by the maintainer on 2026-12-17, with the risk that U3 records. |

### 4.2 The ground contract (C1)

`IGround` gains one pure virtual method, `TerrainProfile computeTerrainProfile(const Coord& start, const Coord& end) const`. `TerrainProfile` is a plain value type in the contract package, with no methods of its own:

- `samples`: a vector of pairs of the distance from the start along the ground and the terrain elevation above the reference surface. The first sample is at distance 0, the last is under the end position, and the distances do not decrease. The ground chooses the spacing, and the terrain is linear between two consecutive samples (D15).
- `startHeight` and `endHeight`: the heights of the two positions above the terrain under them. A negative value means that the position is below the terrain; the ground reports it and the caller decides what it means.
- `referenceSurfaceRadius`: the radius of the surface that the elevations are measured from, infinity for a plane.

`FlatGround` returns two samples at its configured elevation, the horizontal distance between the positions, and an infinite radius. `OsgEarthGround` reports an error (D14); the documentation of the method states that a ground may do so. The header lives in `environment/contract/` because the path loss feature must compile with the `PhysicalEnvironment` feature switched off: `.oppfeatures` lists `inet.environment.ground` and `inet.environment.common` in that feature, but not the contract package, which `TwoRayGroundReflection.h` already includes on the same grounds.

The contract and its two implementations change in one commit, because a pure virtual method without its implementations does not build ([PR-SPLIT-ONE-CHANGE](../../doc/project/rule/pull-request.md#pr-split-one-change)). The method is pure virtual with no default body, as [AR-ORG-CONTRACT-PURITY](../../doc/project/rule/architecture.md#ar-org-contract-purity) requires; a shared base class for grounds is not added, because the grounds share no code ([AR-EXT-REUSE](../../doc/project/rule/architecture.md#ar-ext-reuse)).

### 4.3 The elevation grids and the ground module (C2, C3)

`ElevationGrid` is a plain class: a rectangular array of elevation samples at regular steps of latitude and longitude, with the position of its first sample, its two steps, a bilinear lookup, and a test whether it covers a point. A missing-data sample (`-32768` in `.hgt`, the `NODATA_value` of an ASCII grid) is kept as missing, and a lookup that touches one reports an error. Since revision 8, the projection and the normal give NaN there instead (D18), through a second lookup that returns NaN. Two reader functions fill it from a stream. The `.hgt` reader takes the tile corner from the file name (`N47E019.hgt`), the resolution from the size (3601² or 1201² samples), and reads 16-bit big-endian values in rows from north to south. The ASCII reader parses the six header lines; its values belong to cell centres, so the first sample is half a cell inside `xllcorner`/`yllcorner`, and the `xllcenter`/`yllcenter` variant gives the sample position directly. The readers take a stream so that a unit test can feed them bytes without a 2.9 MB file.

`ElevationMapGround` is the module. Its parameters are the list of elevation files and the path of the coordinate system module (as `OsgEarthGround` has). It loads every file during initialization, so a simulation performs no file input later and a missing file is an initialization error. The grids of ASCII files are in degrees; a grid in metres is follow-up F5. Its three queries work as follows:

- Projection: convert the position to latitude/longitude, look up the elevation, set it as the altitude, and convert back. This costs two conversions for each call, which is irrelevant at the rate of the existing callers.
- Normal: from the projections of the position and of two neighbours one cell away, as `OsgEarthGround` does.
- Profile: as D7 and D8 describe. Between two 1 km waypoints the path is straight in latitude and longitude, and the profile has a sample at each waypoint and at every point where the path crosses a line (a row or a column of samples) of the grid that it is in. Where the path leaves a grid, the samples continue at the lines of the grid that it enters, which may have another cell size or offset (U7). The interpolated surface has a break only at those lines, so no ridge top between two samples of the profile is lost; inside one cell the surface is a bilinear patch, which is close to the straight line that a profile assumes between two samples. Two crossings closer than 10^-6 of a segment count as one. The distance along the ground comes from `wgs84::greatCircleDistance()` between the waypoints, divided among the samples in proportion to their place on the segment. Each sample is looked up in the grid that covers it, so a path may cross from one tile into the next. Revision 3 proposed samples at a uniform spacing of one cell; section 9.1 says why that was wrong.

SRTM elevations are relative to the EGM96 geoid, while a WGS84 coordinate system gives altitudes above the ellipsoid. The ground uses the file values as altitudes unchanged. The difference is nearly constant over a scene and propagation depends only on relative heights; the documentation states it, because it matters to a user who mixes the terrain with GNSS altitudes.

### 4.4 The path loss models (C4 to C9)

All five models share one sequence in `computeReceptionPathLoss()`: take the two positions from the transmission and the arrival, ask the ground for the profile, check D13, insert points into long gaps (D15), raise each terrain point by the Earth bulge d1·d2 / (2·k·R), where d1 and d2 are the distances of the point from the two ends, R is the radius of the reference surface and k is the model's `effectiveEarthRadiusFactor` parameter (default 4/3), and reduce the result to what the model needs. That shared sequence, the free-space term and the two parameters are in an abstract module `TerrainPathLossBase`, which extends `FreeSpacePathLoss` as `TwoRayGroundReflection` does. Five concrete models need it, which is what justifies a base ([AR-EXT-REUSE](../../doc/project/rule/architecture.md#ar-ext-reuse)).

The reduction is where the models differ, and it is separate from the modules: plain functions take a profile and return a short list of knife edges, each with its height above the line between its two reference points and its two distances. The geometry of an edge does not depend on the frequency. The Fresnel parameter of an edge is ν = h·√(2(d1 + d2) / (λ·d1·d2)), so the edge with the largest ν is the same at every frequency, because the wavelength is a common factor. The per-reception object therefore stores only the edges, and `computePathLoss(frequency)` evaluates ν and J(ν) for a handful of edges. Because the functions are plain, a unit test gives them a hand-written profile and checks the edges without a simulation.

| Model | Reduction of the profile | Loss in addition to free space |
| --- | --- | --- |
| `TerrainLineOfSightPathLoss` | whether any raised sample is above the line between the antennas | none if clear, complete if blocked |
| `SingleKnifeEdgePathLoss` | the sample with the largest ν | J(ν) |
| `BullingtonPathLoss` | the equivalent edge where the two horizon rays meet (D9) | J(ν) of the equivalent edge, with the correction term |
| `EpsteinPetersonPathLoss` | the terrain points that a string stretched between the antennas touches; each edge is measured from the line between its two neighbours | the sum of J(ν) over the edges |
| `DeygoutPathLoss` | the main edge of the whole path, then the main edge of each of the two sub-paths (D10) | J(ν) of the main edge plus J(ν) of each sub-edge |

J(ν) is the approximation of ITU-R P.526-16 for the loss of a single knife edge (equation 31): 6.9 + 20·log10(√((ν − 0.1)² + 1) + ν − 0.1) dB for ν > −0.78. Section 4.5.1 of the recommendation sets it to 0 otherwise. The exact loss, which the approximation stands for, is equation 30 of the recommendation, in terms of the Fresnel integrals.

The model names follow the existing ones, which name the method (`SuiPathLoss`, `RicianFading`, `TwoRayGroundReflection`), under [NR-NED-ROLE](../../doc/project/rule/naming.md#nr-ned-role).

### 4.5 Reuse considered

| Proposed addition | Responsibility | Required consumer | Reuse option | Reason for the choice |
| --- | --- | --- | --- | --- |
| `IGround::computeTerrainProfile()` | the terrain between two positions | the five path loss models | repeated `computeGroundProjection()` calls | one coordinate conversion for each sample, and the caller would need the coordinate system to recover elevations (D3, D7) |
| `TerrainProfile` | the result of that query | the same | a vector of `Coord` | scene coordinates are the wrong quantity (D7) |
| `ElevationGrid` and two readers | one grid and its file formats | `ElevationMapGround`; unit tests | none exists; the osgEarth query cannot be used without osgEarth | the file formats must be testable without a module |
| `ElevationMapGround` | the terrain surface from files | the path loss models, `VehicleMobility`, `TwoRayGroundReflection` through `IGround` | `OsgEarthGround` | never built locally or in the CI; needs the OSG visualizer |
| `TerrainPathLossBase` | the shared sequence of section 4.4 | five models | `FreeSpacePathLoss` directly | five copies of the profile handling |
| Knife-edge functions | ν, J(ν), the Earth bulge, the reductions | the models; unit tests | none exists | a claim about a computation needs a unit test without a network |
| Great-circle distance | distance along the ground | `ElevationMapGround` | `wgs84::greatCircleDistance()` | reused, nothing added |

### 4.6 The formulas checked against the recommendation

The formulas of this plan were compared on 2026-12-15 with Recommendation ITU-R P.526-16 (11/2025), "Propagation by diffraction", which the ITU lists as the version in force (`https://www.itu.int/dms_pubrec/itu-r/rec/p/R-REC-P.526-16-202511-I!!PDF-E.pdf`). The recommendation is not copied into the repository.

| Item of this plan | Recommendation | Result |
| --- | --- | --- |
| ν = h·√(2(d1 + d2) / (λ·d1·d2)), with h above the line between the two ends and negative below it | section 4.1, equation 26: ν = h·√((2/λ)·(1/d1 + 1/d2)) | the same |
| J(ν) = 6.9 + 20·log10(√((ν − 0.1)² + 1) + ν − 0.1) dB for ν > −0.78 | section 4.1, equation 31 | the same |
| J(ν) = 0 for ν ≤ −0.78 | section 4.5.1, after equation 52 | the same; section 4.1 itself gives only the range of the approximation |
| Earth bulge d1·d2 / (2·k·R) | section 4.5.1, the term 500·C_e·d_i·(d − d_i) in metres for distances in km, with C_e = 1/r_e | the same |
| R = `wgs84::MEAN_RADIUS` | section 4.4: a_e = k × 6371 km | the same to within 9 m |
| Only points between the two ends are candidate edges | section 4.5.1: the profile index runs from 2 to n − 1 | the same |
| The Bullington construction and its correction term | section 4.5.1, equations 49 to 57 | as remembered: L_b = L_uc + [1 − exp(−L_uc/6)]·(10 + 0.02·d), d in km |
| A three-edge knife-edge method with an empirical correction (the reason of D10 in revision 1) | not present | wrong in revision 1; D10 now gives the correct reason |

The check also found two statements of the recommendation that bear on the design and that revision 1 did not have: the warning about long gaps between profile points, which supports D15, and the rule for consecutive string points, which D16 adopts.

### 4.7 Coverage and missing data (C11, C12; revision 8)

The terrain visualizer of [terrain-visualizer.md](terrain-visualizer.md) has to know where a ground has data before it asks for points, and it has to ask for points near the edge of that area without causing an error. Revision 7 left both open. The contract of `IGround` did not say what the projection and the normal give where a ground has no data, and the three grounds differed: `FlatGround` has data everywhere, `ElevationMapGround` reported an error, and `OsgEarthGround` returned the position with its altitude unchanged when its elevation query failed, which is a wrong point.

`IGround` gains `const std::vector<Polygon>& getCoverage() const` (D17). Each polygon is a region of the x-y plane of the scene; the z coordinates of its points are 0 and mean nothing. Outside all regions, the ground has no data. Inside a region, it may still lack data at some points, such as the missing samples of an SRTM tile. The implementations:

- `FlatGround` returns one rectangle with the corners (±∞, ±∞, 0).
- `ElevationMapGround` returns one polygon for each file: the rectangle of its samples in latitude and longitude, converted to the scene. The corners and points of the edges at most 1 km apart are converted, so that the polygon follows the edges where the coordinate system curves them. Under `SimpleGeographicCoordinateSystem` the polygon is an axis-aligned rectangle.
- `OsgEarthGround` returns the infinite rectangle (D21).

The list is computed once at initialization and returned by reference.

`computeGroundProjection()` and `computeGroundNormal()` return a coordinate whose components are NaN where the ground has no data (D18). `computeTerrainProfile()` keeps reporting an error (D19). The two existing callers of the projection and the normal report an error when they get NaN (D20): `VehicleMobility`, which places a vehicle on the ground, and `TwoRayGroundReflection`, which takes the antenna heights above the ground. `ElevationGrid` gains a lookup that may miss, `findElevation()`, which returns NaN where the grid has no data; `getElevation()` keeps its errors, because the profile uses it.

The coverage and the NaN results are two commits, because one adds a query and the other changes the result of two existing ones ([CR-DEPTH-DIRECTION](../../doc/project/rule/classification.md#cr-depth-direction)). Both break an implementer of `IGround` once more. The release note and the migration section of C1 are therefore extended instead of written again, so that within one release an implementer meets one break with one description.

## 5. Affected components and compatibility

**Source.** New files under `src/inet/environment/contract/` (`TerrainProfile.h`), `src/inet/environment/ground/` (`ElevationGrid`, `ElevationMapGround`) and `src/inet/physicallayer/wireless/common/pathloss/` (the base, five models, the knife-edge functions). Changed files: `IGround.h`, `FlatGround.h/.cc`, `OsgEarthGround.h/.cc`. No path of the [seal registry](../../doc/project/audit/seal-list.md) is touched; it lists only the packet API.

**Features.** The new ground belongs to the existing `PhysicalEnvironment` feature through its package, and the models to `PhysicalLayerWirelessCommon`. No feature is added or renamed. The models include only contract headers of the environment, so `PhysicalLayerWirelessCommon` still builds with `PhysicalEnvironment` off.

**Compatibility.** One change breaks existing code: a class outside INET that implements `IGround` no longer compiles until it implements `computeTerrainProfile()`. This is a deliberate, loud break of a contract for implementers, and it owes a release note under `doc/whatsnew/incompatible/` and a migration guide section ([RR-BREAK-MIGRATE](../../doc/project/rule/release.md#rr-break-migrate), [RR-MIGRATE-FILE](../../doc/project/rule/release.md#rr-migrate-file)); both are in C1. Everything else is additive: no existing parameter, default or module changes, and no existing configuration selects any new module. Revision 8 adds a second method to that break (C11). It also changes one result for existing configurations (C12): where the elevation query of `OsgEarthGround` fails, its projection is now NaN instead of the unchanged position, so `VehicleMobility` over osgEarth stops with an error at such a place instead of driving on at the altitude it had. No other existing configuration reaches a position without data, because `FlatGround` covers the whole plane and `ElevationMapGround` is new.

**Documentation.** [ch-environment.rst](../../doc/src/users-guide/ch-environment.rst) (section "Ground Models") and [ch-transmission-medium.rst](../../doc/src/users-guide/ch-transmission-medium.rst) (section "Path Loss Models").

**Recorded expectations.** No existing baseline is expected to move (A9). The example of C10 may owe new fingerprint entries (U4).

## 6. Future commits and dependencies

The group label of every commit is `terrain-radio-propagation`, the stem of this file ([CR-GROUP-LABEL](../../doc/project/rule/classification.md#cr-group-label)). None of the commits repairs or adds a protocol exchange: they add a geometric query, file readers and analog-domain loss computations. Protocol tests and protocol reviewer documents ([TR-PLAN-PROTOCOL](../../doc/project/rule/testing.md#tr-plan-protocol)) therefore do not apply to any of them; each entry names its unit and module tests instead. All test paths below are proposed and do not exist yet.

| Commit and proposed subject | Dependencies |
| --- | --- |
| C1: `environment: add: terrain profile query of the ground` | none |
| C2: `environment: add: elevation grid with SRTM HGT and ESRI ASCII grid readers` | none |
| C3: `ElevationMapGround: add: ground from elevation grid files` | C1, C2 |
| C4: `pathloss: add: knife-edge diffraction computations over a terrain profile` | C1 |
| C5: `pathloss: add: TerrainLineOfSightPathLoss, path loss that terrain blocks` | C1, C4 |
| C6: `pathloss: add: SingleKnifeEdgePathLoss, diffraction over the dominant terrain edge` | C5 |
| C7: `pathloss: add: BullingtonPathLoss, diffraction over the Bullington equivalent edge` | C5 |
| C8: `pathloss: add: EpsteinPetersonPathLoss, diffraction over successive terrain edges` | C5 |
| C9: `pathloss: add: DeygoutPathLoss, diffraction over the main terrain edge and its sub-edges` | C5, C8 |
| C10: `examples: add: radio propagation over a real-world terrain` | C3, C6 to C9 |
| C11: `environment: add: coverage of the ground` (revision 8) | C3 |
| C12: `environment: change: NaN ground projection and normal where the ground has no data` (revision 8) | C11 |

C6, C7 and C8 are independent of each other; C9 reuses the stretched-string analysis that C8 adds (D16). The series can stop after any of C5 to C9 and still be complete.

### C1: environment: add: terrain profile query of the ground

Purpose and scope: section 4.2. It adds `TerrainProfile.h`, the method in `IGround.h`, its implementation in `FlatGround`, and the override in `OsgEarthGround` that reports the error of D14. It adds the release note `doc/whatsnew/incompatible/environment-ground-terrain-profile.txt` and the migration section `doc/src/migration-guide/development/environment-ground-terrain-profile.rst`, which tell an implementer of `IGround` what to add.

Tests to write: a probe module `tests/unit/lib/TerrainProfileTest.{cc,ned}`, modelled on the existing [ObstacleLossTest](../../tests/unit/lib/ObstacleLossTest.cc): at the last initialization stage it takes the ground of the physical environment, calls `computeTerrainProfile()` for two configured positions, and prints the samples, the two heights and the radius. `tests/unit/TerrainProfile_FlatGround_1.test` uses it over a `FlatGround` at elevation 100 m with positions at z = 110 m and z = 130 m, 3 km and 4 km apart in x and y: it expects two samples at distances 0 and 5000 m with elevation 100 m, heights 10 m and 30 m, and an infinite radius. A second case puts one position at z = 90 m and expects the height −10 m.

Verification: the unit test above (A2 for the flat ground). For A9, the fingerprint entries of the four working directories that configure `FlatGround` (section 2) are expected to pass unchanged; this is regression evidence that the commit is inert, and it cannot show that the new method is right. Limit: the `OsgEarthGround` override is not compiled by any available build (U3).

### C2: environment: add: elevation grid with SRTM HGT and ESRI ASCII grid readers

Purpose and scope: the `ElevationGrid` class and the two reader functions of section 4.3, in `src/inet/environment/ground/`. No module uses them yet; they are a separate commit because they stand alone with their own tests ([PR-SPLIT-PREPARE](../../doc/project/rule/pull-request.md#pr-split-prepare)).

Tests to write, all in `tests/unit/` and without a network:

- `ElevationGrid_Lookup_1.test`: a 3×3 grid built in memory. It checks the value at a sample, at the middle of an edge and at the middle of a cell (the mean of four samples), the coverage test at and beyond each border, and the error for a lookup that touches a missing sample.
- `ElevationGrid_SrtmHgt_1.test`: a 1201² stream generated in the test, where each sample encodes its own row and column. It checks the big-endian byte order, that the first row is the northern edge, that the corner comes from the name `N47E019` (and `S01W002` for the two negative signs), that the step is 1/1200 degree, and that a stream of another size is an error.
- `ElevationGrid_AsciiGrid_1.test`: a small grid given as text. It checks the header keys in both the `xllcorner` and the `xllcenter` form, the half-cell offset of the first form, the row order, the `NODATA_value`, and the errors for a missing header key and for too few values.

Verification: these tests establish the lookup and the two formats (A1 at the level of the class). They do not show that a module uses them.

### C3: ElevationMapGround: add: ground from elevation grid files

Purpose and scope: the module of section 4.3, its NED file, the "Ground Models" section of the users guide, and the release note `doc/whatsnew/compatible/environment-elevation-map-ground.txt`.

Tests to write, in `tests/unit/`, with the probe of C1 and a `SimpleGeographicCoordinateSystem` anchored at latitude 0, where one degree is 111320 m in both directions:

- `TerrainProfile_ElevationMapGround_1.test`: an inline ASCII grid that is a plane tilted along the longitude. The profile along the slope has a sample spacing of one cell, elevations that rise linearly, the reference radius `wgs84::MEAN_RADIUS`, and end heights equal to the configured altitudes minus the terrain. A second case crosses the border between two inline grids and expects a continuous profile. A third case ends outside the grids and expects the error of A1.
- `TerrainProfile_ElevationMapGround_2.test`: the same grid under `Wgs84AnchoredGeographicCoordinateSystem` over a 50 km path at latitude 47°. The probe compares each profile elevation with the elevation at the exactly converted scene point of the same fraction of the line, on a grid whose slope makes a 1 m horizontal error visible. This bounds the waypoint approximation of D8.
- `ElevationMapGround_Projection_1.test`: `computeGroundProjection()` and `computeGroundNormal()` on the tilted plane give the interpolated elevation and the normal of the plane.

Verification: A1 and A2 through the production module and the production file path for ASCII grids. Limit: no test loads a `.hgt` file through the module, because a valid file is 2.9 MB; the reader is covered by C2, and the choice of the reader from the file name is covered only by the example of C10.

### C4: pathloss: add: knife-edge diffraction computations over a terrain profile

Purpose and scope: plain functions in `src/inet/physicallayer/wireless/common/pathloss/` for the Fresnel parameter, J(ν), the Earth bulge, and the clearance of a profile relative to the line between the antennas. No module uses them yet.

Tests to write: `tests/unit/KnifeEdgeDiffraction_1.test`. The external reference ([TR-VALIDATE-EXTERNAL](../../doc/project/rule/testing.md#tr-validate-external)) is the exact knife-edge loss from the Fresnel integrals, −20·log10(|F(ν)|), for which J(ν) is an approximation: the test lists exact values for ν = −0.7, 0, 1 and 2.4, computed outside INET (the script and its output go into `plan/evidence/terrain-radio-propagation/`), and requires J(ν) within 0.5 dB of each, and exactly 0 at and below −0.78. The value at ν = 0 has a closed form, 20·log10(2) = 6.02 dB. It also checks ν for one hand-computed geometry, the bulge at the middle of a 20 km path for k = 4/3 (5.88 m for R = 6371 km) and for an infinite radius (0), the clearance of a three-sample profile, and the subdivision of D15: a two-sample profile of 1 km yields points 10 m apart with linearly interpolated elevations, and a profile whose gaps are already shorter is returned unchanged.

Verification: the computation claims behind A4 and A7. The reference is equation 30 of the recommendation (section 4.6).

### C5: pathloss: add: TerrainLineOfSightPathLoss, path loss that terrain blocks

Purpose and scope: `TerrainPathLossBase` and the first model. The base cannot be tested without a concrete model, and this model is the smallest one, so the two do not divide. It also adds the "Path Loss Models" entry of the users guide and the release note `doc/whatsnew/compatible/radio-terrain-path-loss.txt`, which C6 to C9 extend.

Tests to write, in `tests/module/`, on one fixture: a `ScalarRadioMedium`, a physical environment with an `ElevationMapGround` on an inline ASCII grid, a `SimpleGeographicCoordinateSystem`, and two `WirelessHost` nodes with `ApskScalarRadio`, placed by latitude, longitude and altitude, of which one sends one ping. The observation is the reception power in the log line of the receiver's "Reception started", which the existing [LogNormalShadowing_Correlated_1.test](../../tests/module/LogNormalShadowing_Correlated_1.test) extracts the same way. This path enters through the radio medium and the analog model, so it shows that the model is integrated, which a call to the functions of C4 cannot show.

- `TerrainPathLoss_LineOfSight_1.test`: a grid with one ridge of 300 m between hosts 10 km apart with 10 m masts. Case 1, ridge present: no reception with a non-zero power. Case 2, the same grid without the ridge: the free-space power, given in the test with its formula. Case 3, masts of 400 m over the ridge: the free-space power (A6).
- `TerrainPathLoss_Errors_1.test`: no `ground` submodule gives the error of A8; a host at altitude 0 over terrain at 100 m gives the error of D13.
- `TerrainPathLoss_FlatGround_1.test`: `FlatGround`, hosts 1 km apart at 50 m: the same power as a run of the same network with `FreeSpacePathLoss` (A3 for this model; C6 to C9 add their model to this test).

Verification: A6, A8, and A3 for the first model.

### C6: pathloss: add: SingleKnifeEdgePathLoss, diffraction over the dominant terrain edge

Purpose and scope: the reduction to the sample with the largest ν, the module, its documentation entry.

Tests to write: `tests/unit/TerrainDiffraction_SingleKnifeEdge_1.test` gives the reduction a hand-written profile with two peaks and expects the peak with the larger ν, including a case where the lower peak wins because it is closer to an end. `tests/module/TerrainPathLoss_SingleKnifeEdge_1.test` uses the fixture of C5 with one ridge and `effectiveEarthRadiusFactor = inf`, so that the expected value needs no bulge: the test states the geometry, the hand-computed ν, J(ν) and the expected power (A4). A grazing case over `FlatGround`, with both antennas 1.5 m high and 1 km apart at 2.4 GHz, expects the loss of the midpoint, where the clearance of 1.5 m against a first Fresnel zone radius of 5.59 m gives ν = −0.38; this shows that D15 reaches the production path. A second configuration of the same test uses `DimensionalRadioMedium` at two centre frequencies and expects the two powers to differ by the difference of J(ν) at the two wavelengths (A7).

Verification: A4, A7, and A3 through the extended flat-ground test.

### C7: pathloss: add: BullingtonPathLoss, diffraction over the Bullington equivalent edge

Purpose and scope: the horizon-ray construction (D9), the module, its documentation entry.

Tests to write: `tests/unit/TerrainDiffraction_Bullington_1.test` with a two-peak profile whose horizon rays intersect at a hand-computed point, and with a clear path, where the construction takes the point with the largest ν. `tests/module/TerrainPathLoss_Bullington_1.test` on a two-ridge grid, with the expected power derived in the test from the equivalent edge and the correction term.

Verification: A5 for this method. The expected values follow equations 49 to 57 of the recommendation (section 4.6), which the source comments cite by number.

### C8: pathloss: add: EpsteinPetersonPathLoss, diffraction over successive terrain edges

Purpose and scope: the stretched-string reduction, the module, its documentation entry.

Tests to write: `tests/unit/TerrainDiffraction_EpsteinPeterson_1.test`: a profile with three peaks of which the middle one lies under the string between the other two, so it expects two edges, each with its height above the line between its neighbours; a one-peak profile expects the same single edge as C6; a clear path expects the rule of D11; a rounded hill given by five consecutive samples that all touch the string expects one edge (D16). `tests/module/TerrainPathLoss_EpsteinPeterson_1.test` on the two-ridge grid of C7, with the expected power as the sum of the two hand-computed J(ν).

Verification: A5 for this method. The external reference for the two-ridge value is the published definition of the method (U2).

### C9: pathloss: add: DeygoutPathLoss, diffraction over the main terrain edge and its sub-edges

Purpose and scope: the main-edge reduction limited to three edges (D10), the module, its documentation entry.

Tests to write: `tests/unit/TerrainDiffraction_Deygout_1.test`: a three-peak profile expects the main edge and one sub-edge on each side, with the sub-edge heights measured from the lines between the main edge and the ends; a five-peak profile still expects three edges; a main edge with ν ≤ −0.78 expects no loss; the rounded hill of C8 expects one edge and no sub-edge on the same hilltop (D16). `tests/module/TerrainPathLoss_Deygout_1.test` on the two-ridge grid of C7.

Verification: A5 for this method, with the reference of U2.

### C10: examples: add: radio propagation over a real-world terrain

Purpose and scope: `examples/wireless/terrain/` with a network of a few stationary radios on both sides of a hill, one configuration for each of the five models and one for `FreeSpacePathLoss`, and an ASCII grid of about 10 km × 10 km at 3 arc-second resolution cropped from SRTM data (about 60 KB; the largest map file in the repository today is `examples/openstreetmap/obuda.osm` at 2.7 MB). A README beside the grid states its source, its licence and how it was produced (revision 3 expected a `gdal_translate` command; GDAL is not installed on the development machine, so a script cut the grid, section 9.1). The proposed area is the Buda hills, next to the area of the existing OpenStreetMap example; the final choice is made at implementation.

Verification: each configuration runs to its time limit, and the reception powers of one link across the hill are ordered as the models predict (free space highest, line of sight none). This is a demonstration, not a validation against measurements. Whether the example owes fingerprint entries is U4.

### C11: environment: add: coverage of the ground

Purpose and scope: section 4.7, D17 and D21. It adds `getCoverage()` to `IGround` and to its three implementations, and it extends the release note and the migration section of C1 with the new method.

Tests to write: a probe module `tests/unit/lib/GroundCoverageTest.{cc,ned}`, which prints the coverage of the ground of the physical environment, and its projection and normal at a list of positions. `tests/unit/GroundCoverage_FlatGround_1.test` expects one rectangle with infinite corners. `tests/unit/GroundCoverage_ElevationMapGround_1.test` uses the two grids of `TerrainProfile_ElevationMapGround_5.test` and expects two rectangles, with the scene coordinates of their corners and of the points of their edges, and the projection at a position inside each.

Verification: the two unit tests, with expected values computed outside INET by the evidence script of the ground. Limit: the override of `OsgEarthGround` is not compiled (U3).

### C12: environment: change: NaN ground projection and normal where the ground has no data

Purpose and scope: section 4.7, D18 to D21. It changes the contract text of the two queries, `findElevation()` of `ElevationGrid`, the two queries of `ElevationMapGround` and the projection of `OsgEarthGround`, and it adds the error checks of `VehicleMobility` and `TwoRayGroundReflection`. It extends the release note of C1 with the changed result of `OsgEarthGround`.

Tests to write: `tests/unit/GroundCoverage_ElevationMapGround_2.test` expects NaN for the projection and the normal outside both grids and at a missing sample, and the values of C11 inside. The module tests `tests/module/GroundNoData_TwoRayGroundReflection_1.test` and `tests/module/GroundNoData_VehicleMobility_1.test` put a radio, and a vehicle, outside the data of an `ElevationMapGround`, and expect the error that names the position.

Verification: the three tests, and the unchanged results of all earlier unit and module tests of the series. Limit: the change of `OsgEarthGround` is not compiled (U3).

## 7. Verification methods and expected results

This section states the methods as revision 3 planned them, before anything but the benchmark of section 2 was executed. Section 9 gives what was executed and what it gave.

Build before any test, from the checkout root, as [run-the-gates.md](../../doc/project/guide/run-the-gates.md) prescribes: `make -j$(nproc) MODE=debug`. The probe module of C1 is part of the unit test library under `tests/unit/lib/`, which the unit test runner builds.

The runner commands have the form that the repository's own documents use (for example `tests/protocol/wifi/5ghz-band-centers.md` line 52); the selectors are proposed, because their targets do not exist yet:

```sh
opp_run_unit_tests --load . -p inet -m debug -f '(TerrainProfile|ElevationGrid|ElevationMapGround|KnifeEdgeDiffraction|TerrainDiffraction)_.*\.test$'
opp_run_module_tests --load . -p inet -m debug -f 'TerrainPathLoss_.*\.test$'
doc/project/enforcement/check-architecture.sh src/inet/environment
doc/project/enforcement/check-architecture.sh src/inet/physicallayer/wireless/common/pathloss
doc/project/enforcement/whatsnew.py check
```

For A9, run the fingerprint entries of `examples/mobility`, `showcases/wireless/pathloss`, `showcases/wireless/errorrate` and `tutorials/wireless` with the working-directory selector of `opp_run_fingerprint_tests` after C1; all are expected to pass unchanged. Each commit must build and pass its own tests ([PR-SERIES-BUILDS](../../doc/project/rule/pull-request.md#pr-series-builds)), and a release build (`make -j$(nproc) MODE=release`) is a compile check before a push.

**What the tests cannot establish.** They show that each model computes what its definition says. They do not show that any of these methods predicts a real path well; that would need measurements or the validation data of a full model (F3, F4). They do not cover `.hgt` loading through the module (C3), the `OsgEarthGround` override (U3), or run time at scale.

## 8. Risks, unresolved decisions, and approval scope

**Unresolved assumptions.**

- U1. Resolved in revision 2. The formulas attributed to ITU-R P.526 were written from memory in revision 1 and are now checked against the recommendation in force; section 4.6 gives the result. Nothing remains blocked by it.
- U2. The two-ridge reference values of C8 and C9 need a source outside INET. Section 4.3 of the recommendation defines the geometry of both two-edge forms (each edge as the source for the next, and a main edge with a secondary edge on the sub-path), and the tests can cite it for which heights and distances enter each ν. The models do not apply the two-edge correction terms of that section (equations 39 and 41), which are defined for two edges only, so the totals are a hand calculation from that geometry, written out in the test. To strengthen it: a published worked example with more than two edges, if one is found.
- U3. `OsgEarthGround` is not compiled locally or in the CI, so its override of C1 cannot be verified here. After D14 it is a declaration and one statement that throws. To check: build once with an OMNeT++ that has osgEarth. Revision 8 adds `getCoverage()` and the NaN projection to this class (D21); they are not compiled either. With D21, a failed elevation query of osgEarth, for example for a tile that osgEarth has not loaded yet, gives NaN, which `VehicleMobility` and `TwoRayGroundReflection` now report as an error (D20); before, they continued with the altitude unchanged. Whether osgEarth answers such a query at the initialization of a simulation is not known; it needs the same build to find out.
- U4. Whether a new example owes entries in `tests/fingerprint/store.json`. Existing examples under `examples/wireless/` have entries. A new entry is a recorded expectation and needs its own approval under [TR-BASELINE-DELIBERATE](../../doc/project/rule/testing.md#tr-baseline-deliberate). This affects C10 only.
- U5. C10 needs SRTM data from an outside source and a statement of its licence. Decided on 2026-12-17 (section 9.8): the data stays as it is, and the README states its source and its licence only as far as an official source supports them.
- U6. The example has no entry in `tests/smoke/sim-time-limits.json`, the file of the smoke-test time limits that a tool writes. Like U4, it is a recorded expectation that this change does not add on its own.
- U7. Resolved in revision 7 (section 9.6). Up to revision 6, `ElevationMapGround` took the grid lines for the samples of one 1 km segment of a profile from one grid, the grid that covers the path where the segment starts. When the path crossed into a grid of another cell size or offset, the samples from the border to the next waypoint were not at the lines of the second grid, and a ridge top there could be cut as section 9.1 describes.

**Risks.**

- The cost of a profile for each reception grows with the number of radios in range: about 3 µs for a 10 km path, so about 0.3 ms for a transmission with 100 receivers. This is accepted for the first version; F6 is the remedy if a study needs it.
- Without F1, placing nodes on the terrain is manual. D13 makes the mistake visible, but the feature is awkward to use until F1 exists.
- The Bullington and Deygout variants (D9, D10) are choices among published variants. The documentation of each model must state its variant so that a user can compare results with other tools.

**Approval scope.** The header of this plan records the approval and what it covers. Section 9.4 lists what remains for the maintainer after the implementation. No sealed path is involved.

## 9. Implementation record (revision 4)

The series C1 to C10 is on the branch `topic/terrain-radio-propagation`, as ten commits after the commit of this plan, with the subjects of section 6. Nothing is pushed.

### 9.1 Differences from revision 3

**The sampling of a profile (section 4.3, C3). This is a change of the design.** Revision 3 sampled a profile at a uniform spacing of one cell. The first module test of C5 showed the defect: a ridge of 300 m whose top lies on a column of the grid appeared in the profile as 273 m, because the uniform samples fell on the two sides of the column and the interpolated surface between them is lower than the top. A diffraction model depends on exactly that height, and section 4.1 (D6) keeps the native grid for the same reason. The profile now has a sample at every crossing of a grid line, where the interpolated surface has its only breaks, and at the 1 km waypoints of D8. `ElevationGrid::covers()` and the lookup accept a position up to 10^-9 of a cell outside the border, because a computed crossing on the border of a grid can land a rounding error outside it. The number of samples is about the number of rows plus the number of columns that the path crosses, which is at most 1.41 times the count of revision 3, so the cost estimate of section 2 holds in its order. The case of a path that crosses into a grid of another cell size or offset was resolved later (U7, section 9.6).

**One base class with two hooks (section 4.4, C5).** `TerrainPathLossBase` has the hooks `computeKnifeEdges(profile)` and `computeDiffractionLoss(edges, wavelength)`, and its reception object stores the path length and the edges. All five models use it, also the line-of-sight model: its one edge is the highest terrain point relative to the line between the antennas, and its loss is complete if that point is above the line and none otherwise. The table of section 4.4 describes the same behavior; the difference is that there is no second mechanism for the model without diffraction.

**Initialization stages (C5).** A path loss submodule gets one initialization stage unless it overrides `numInitStages()`. `TerrainPathLossBase` overrides it, because it takes the ground at the stage of the physical environment. `TerrainPathLoss_Errors_1.test` found this: without the override the check for a missing ground never ran and the first reception crashed.

**The stretched string (D16, C8).** A terrain point counts as touching the string when it is within 1 mm of it. The knife edge of a run of touching points is at the intersection of the string part that arrives at the run and the part that leaves it, limited to the run. Revision 3 said "where the string enters and leaves the run" without the place of the edge.

**Storage (C2).** The grid stores elevations as `float`, 4 bytes for each sample: 52 MB for a 1 arc-second tile and 5.8 MB for a 3 arc-second tile.

**Distances.** The profile measures along the ground on the mean sphere of WGS84, and the free-space term uses the distance in the scene, as every path loss model does. The two differ by 0.1 % under `SimpleGeographicCoordinateSystem` (111320 m for a degree in the scene, 111195 m on the sphere) and by 0.3 % for the east-west path of the example under `Wgs84AnchoredGeographicCoordinateSystem` (5115.3 m and 5099.7 m). The Fresnel parameter changes by half of that. The tests state both distances where they compute an expected power.

**Tests.** The cases are those of section 6, in more files and with other names:

- C1: `TerrainProfile_FlatGround_2.test` holds the case of the position below the ground. `tests/unit/lib/Makefile`, a generated file that the repository tracks, lists the probe.
- C3: `TerrainProfile_ElevationMapGround_1.test` (one grid), `_2` (two grids of different cell sizes, from a fine grid into a coarse one), `_3` (the error for a path that leaves the data; the error names the first sample without data, not the end of the path), `_4` (the bound of the waypoint approximation under `Wgs84AnchoredGeographicCoordinateSystem`: 2.0 cm measured against a bound of 2.1 cm) `_5` (a ridge on a line of a fine grid just behind the border of a coarse one, added in revision 7) and `ElevationMapGround_Projection_1.test`.
- C5 to C9: a module test with several cases is one file with ini iteration variables, one run for each case, and its expected powers are the lines `run <n> receiver <id> power <value>` that an awk command takes from the log. `TerrainPathLoss_Errors_1.test` (no ground) and `_Errors_2.test` (antenna below the terrain) are separate, because each ends with an error. `TerrainPathLoss_SingleKnifeEdge_1.test` is the ridge at 2.4 GHz and 5 GHz, `_2` the grazing path over `FlatGround`, `_3` the dimensional medium. `TerrainPathLoss_FlatGround_1.test` runs `FreeSpacePathLoss` and the five models.
- The scripts that compute the expected values outside INET are in `plan/evidence/terrain-radio-propagation/`: `knife-edge-exact-loss.py` (C4), `elevation-map-ground-expected.py` (C3), `terrain-path-loss-expected.py` (C5 to C9) and `example-path-loss-check.py` (C10).

**The example (C10).** The grid `budahills.asc` (145 x 109 samples, 63 KB) was cut from the tile by a script that copies the values, because GDAL is not installed; the README gives the rows and columns of the cut. The radios work at 169 MHz with 500 mW and a sensitivity of -105 dBm, chosen so that the models fall on both sides of the threshold. The source of the data is U5. The release note of the models names the example.

### 9.2 What was executed and what it gave

All runs are debug builds on the development machine, in the worktree of the branch.

- Unit tests `(TerrainProfile|ElevationGrid|ElevationMapGround|KnifeEdgeDiffraction|TerrainDiffraction)_*`: 15 tests, all pass. J(ν) is within 0.13 dB of the exact loss from the Fresnel integrals for ν from -0.7 to 5.
- Module tests `TerrainPathLoss_*`: 10 tests, all pass. Values that the simulation and the independent script both give: free space 0.0984391 pW at 10018.8 m and 2.4 GHz; behind the ridge 0 W (line of sight), 0.00182239 pW (single knife edge, 17.3253 dB) and 0.000213068 pW at 5 GHz (20.2713 dB); grazing over flat ground 2.8793 dB; Bullington 26.9571 dB over one ridge and 35.2608 dB over two; Epstein-Peterson 33.8579 dB and Deygout 35.2557 dB over the two ridges; all five models 9.88096 pW over flat ground with high antennas, the value of `FreeSpacePathLoss` (A3).
- A9: the 72 fingerprint entries of `examples/mobility`, `showcases/wireless/pathloss`, `showcases/wireless/errorrate` and `tutorials/wireless` pass unchanged. They were run after C1 only; no later commit changes code that an existing simulation uses.
- Gates: `check-commits.sh` passes for every commit; `check-interfaces.sh src/inet/environment`, `check-architecture.sh src/inet/physicallayer/wireless/common/pathloss` and `whatsnew.py check` pass. `check-architecture.sh src/inet/environment` fails before and after the change with the same output, for `OsgEarthGround.cc` (AR-ORG-VIS-SPLIT), which this change does not cause.
- The example: each of the six configurations runs to its time limit. The power of the link across the hill is 380.777 pW with free space, 0 W with line of sight, and reduced by 31.68 dB (single knife edge), 38.39 dB (Epstein-Peterson), 42.06 dB (Bullington) and 45.41 dB (Deygout). `example-path-loss-check.py`, which samples the grid every 2 m along the path and not at the grid lines, gives 31.676 dB and 42.058 dB for the single knife edge and Bullington; it does not compute the other two. The four knife-edge configurations give the same powers with the whole `N47E018.hgt` tile in place of the cropped grid, which is the only run that loads a `.hgt` file through the module.
- Every commit on its own: after the series was complete, each of the ten commits C1 to C10 was checked out in turn, built (the library and the unit test library), and its feature tests were run. Every build succeeded and every test that exists at the commit passed: 2, 5, 10, 11, 11, 12, 13, 14, 15 and 15 unit tests, and 4, 7, 8, 9, 10 and 10 module tests from C5 on. This matters because C2 and C3 were rewritten after C5 found the sampling defect.

The runner scripts `opp_run_unit_tests`, `opp_run_module_tests` and `opp_run_fingerprint_tests` that are first on the PATH of the development machine fail at start (a Python 3.12 environment with a numpy built for 3.13). The runs used the same scripts from the opp_repl checkout. This is a problem of the machine, not of the change.

### 9.3 What was not verified

- No release build, and no run of the whole unit, module or fingerprint suites; only the tests and the working directories named above.
- The override in `OsgEarthGround` is not compiled by any available build (U3).
- No test in the repository loads a `.hgt` file through the module; the run with the whole tile was done by hand (section 9.2).
- The Epstein-Peterson and Deygout results of the example have no independent computation; their reductions are covered by the unit and module tests on synthetic profiles.
- Nothing shows how well any of the models predicts a real path (section 7).

### 9.4 For the maintainer

- The change of the profile sampling (section 9.1) replaced a statement of the approved design, so it needed approval ([PLR-REVISION](../../doc/project/rule/planning.md#plr-revision)). It was implemented before that approval, because the approved sampling gave wrong ridge heights and every later commit depends on the profile. Approved by the maintainer on 2026-12-15 (revision 5).
- D9: the correction term of the Bullington model. Settled on 2026-12-15: the maintainer kept it, and asked for the NED documentation to say what it is (section 9.5).
- U4 and U6: no fingerprint entry and no smoke time limit for the example. The maintainer accepted this on 2026-12-15; the series adds none.
- U5: the source of the terrain data and the wording of its licence statement. Deferred by the maintainer on 2026-12-15, decided on 2026-12-17 (section 9.8).
- U7: the grid lines of a profile that crosses into a grid of another resolution. Resolved on 2026-12-15 at the maintainer's request (section 9.6).

### 9.5 The Bullington model checked against the recommendation (revision 6)

The text of ITU-R P.526-16 (edition 11/2025, the Word document of the ITU) was compared with `computeBullingtonKnifeEdge()` and `computeBullingtonLoss()`. Equations 49 to 57 of section 4.5.1 match the code: the slopes of the two horizon lines with the Earth bulge (49, 53), the slope of the line between the antennas (50), the line-of-sight case with the largest ν (51, 52), the distance and the Fresnel parameter of the Bullington point (54, 55, 56), and the correction (57), with the path length in km. The recommendation leaves one case undefined: terrain that touches the line between the antennas, where equation 54 divides by zero. The code takes the touching point there (ν = 0), which is the limit of the formula.

The recommendation does not justify the size of the correction. Section 4.5 calls it "a tapered correction to provide a smooth transition between LoS and trans-horizon", and section 4.5.2 uses the result of section 4.5.1 as the first term of its general method for terrestrial paths, L = Lba + max(Lsph − Lbs, 0) (equation 66), where Lsph is the diffraction loss over the smooth spherical Earth (section 3.2) and Lbs the Bullington loss of a smooth surface fitted to the path. So `BullingtonPathLoss` computes Lba, and F3 would add the second term. Revision 3 and the first version of the NED documentation and of the comment of `computeBullingtonLoss()` said that the term accounts for the terrain that one edge does not represent; that was an assumption, and the recommendation does not say it.

The maintainer decided on 2026-12-15 to keep the correction and to extend the NED documentation. The documentation of `BullingtonPathLoss` now states the purpose that the recommendation gives, that the model is the first term of the general method, and that results should be compared with the Bullington loss of another tool, not with its result of the general method. The comment of `computeBullingtonLoss()` in `KnifeEdgeDiffraction.h` now gives the same purpose. Both changes are in the commit of C7. After them, the debug build succeeds, and the ten module tests `TerrainPathLoss_*`, the unit test `TerrainDiffraction_Bullington_1` and the Bullington configuration of the example pass; no later commit changes the NED file, and the change of the header is to a comment only.

### 9.6 The grid lines of a profile across grids (revision 7)

The maintainer asked on 2026-12-15 for U7 to be resolved, with a new test. `ElevationMapGround::computeTerrainProfile()` now cuts each 1 km segment where it leaves the extent of the grid that it is in, and continues the rest of the segment with the lines of the grid that it enters (`findGrid()` at a point just beyond the border). Where no file continues, the samples keep the lines of the last grid, so the error for a path that leaves the data still names the first sample without data, as `TerrainProfile_ElevationMapGround_3.test` expects.

`TerrainProfile_ElevationMapGround_5.test` is the new test: a western grid with cells of 0.004 degrees at 100 m next to an eastern grid with cells of 0.001 degrees, with a ridge of 300 m on the column at the longitude 0.013, one line behind the border at 0.012. The expected profile has 12 samples, with the ridge at its full height. With the code of revision 6 the test fails: that code gave 7 samples, all at 100 m, so the ridge was missing from the profile. `TerrainProfile_ElevationMapGround_2.test` changes its expectation: beyond the border of its fine western grid, its samples now follow the lines of the coarse eastern grid, so the profile has 8 samples instead of 10, with the same elevations, because its terrain is a plane. `elevation-map-ground-expected.py` computes the expected values of both.

The change is in the commit of C3, whose message describes it. After it, the debug build succeeds, the 16 unit tests and the 10 module tests of the feature pass, and the six configurations of the example give the same powers as before, because the example has one file. The later commits are unchanged.

### 9.7 Coverage and missing data (revision 9)

C11 and C12 are on the branch, after the commit of revision 8, as `environment: add: coverage of the ground` and `environment: change: NaN ground projection and normal where the ground has no data`. The code follows section 4.7, with four details that the section does not state:

- `ElevationMapGround` computes its coverage in the initialization stage of the physical environment, because the coordinate systems compute their state in the local stage and the order of the modules within one stage is not fixed. `getCoverage()` reports an error if a caller asks before that stage.
- The projection of `ElevationMapGround` takes the elevation from the first grid that has data at the point, not from the first grid that covers it. The two differ only on the common border of two files where the first one has a missing sample.
- The normal of `ElevationMapGround` is NaN also where one of the two neighbors that it takes the slope from has no data, although the point itself has data. `GroundCoverage_ElevationMapGround_2.test` checks such a point next to a missing sample.
- The checks of `VehicleMobility` and `TwoRayGroundReflection` are protected methods `computeGroundProjection()` of the two classes, which call the ground and report the error with the position.

A defect outside the scope was found while writing `GroundNoData_VehicleMobility_1.test`: `VehicleMobility::readWaypointsFromFile()` crashes with a segmentation fault on an empty line of the waypoint file, because it passes the null result of `cStringTokenizer::nextToken()` to `atof()`. The test avoids the empty line; the defect is not fixed in this series.

After the two commits, and again at the tip of the branch, a replay built each commit in debug mode and ran the unit tests of the ground, the profile, the diffraction and the terrain map, and the module tests `GroundNoData_*` and `TerrainPathLoss_*`: 18 unit and 10 module tests pass after C11, and 19 unit and 12 module tests after C12. The six configurations of the example give the same received powers as before the two commits, line by line. The fingerprint entries under `examples/mobility` (which uses `VehicleMobility` over `FlatGround`), `showcases/wireless/pathloss` (which uses `TwoRayGroundReflection`), `tutorials/wireless` and `showcases/visualizer` pass unchanged at the tip: 95 entries. The changes of `OsgEarthGround` are not compiled (U3).

### 9.8 Decisions of 2026-12-17 (revision 10)

The maintainer went through the open decisions of this plan and of the plan of the terrain visualizer one by one, and confirmed D19, D20 and D21 as section 4.1 states them. For D21 the risk of U3 was named: a NaN from a query that osgEarth cannot answer now stops a simulation where it used to continue with a wrong altitude.

For U5 the maintainer chose to keep the data and to have the licence statement checked against an official source. The pages of NASA Earthdata and of the LP DAAC on the use of the data refused the automated request (HTTP 403), and the documentation directory of version 2.1 at the USGS needs a login. The page of the USGS EROS archive on SRTM ([USGS EROS Archive - SRTM](https://www.usgs.gov/centers/eros/science/usgs-eros-archive-digital-elevation-shuttle-radar-topography-mission-srtm-1)) states "Sources/Usage: Public Domain." The README of the example now quotes that statement with the address of the page, names the mirror and the reason for using it, and says that the version 2.1 is inferred from the layout and the dates of the tile, which was not compared with an official copy. The earlier sentence, that NASA and the USGS distribute the data without restrictions on use, was not supported by a page that could be read, and is gone. The change is folded into C10, whose message now says the same; no value of the example changes.
