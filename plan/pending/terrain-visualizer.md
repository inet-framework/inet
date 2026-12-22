# Implementation plan: canvas visualization of the terrain

Checkout and revision: the plan was prepared on `/home/andras/projects/Simu5G-fork/inet-terrain`, branch `topic/terrain-radio-propagation`, after commit `83d11c2381` ("plan: change: record the resolution of the grid lines of profiles across grids"). It builds on the terrain ground of [terrain-radio-propagation.md](terrain-radio-propagation.md), including its revision 8 (the coverage of a ground and the NaN results of its queries, C11 and C12 there).

Plan revision: 4, 2026-12-18. Revision 4 changes the subject of T2 to the prefix `visualizer`, for the reason that revision 11 of [terrain-radio-propagation.md](terrain-radio-propagation.md) gives: T2 changes several classes and NED types of the visualizer, so the scope `src.visualizer` of its trailer is right and the class name moves into the topic. Revision 3, 2026-12-17: Revision 3 records the maintainer's decisions on V2 to V9, on the details of section 9.1, on the view of the example and on the shape of the commits, and their implementation (section 10). Revision 2, 2026-12-17: the implementation of T1 to T3 (section 9). Revision 1, 2026-12-17: the proposal.

Approval: on 2026-12-17 the maintainer asked for a new plan for the terrain visualizer, separate from the plan of the propagation models, and for its implementation together with the plan, with the visualization added to the existing terrain example. The design follows the discussion of 2026-12-16, where the maintainer chose a canvas visualizer (not OSG), and decided the coverage query and the NaN results of the ground that this visualizer relies on. On 2026-12-17, in a walkthrough of the open decisions, the maintainer decided V2 to V9, changing V2, V3 and V7 from the proposal of revision 1, approved the details of section 9.1, chose the view of the example (section 10.1), decided that the changes are folded into T1 to T3, and asked for the implementation (revision 3). The link profile plot and the other parts that section 3 excludes are not covered.

## 1. Problem and intended behavior

A simulation over `ElevationMapGround` shows nothing of its terrain. In the example `examples/wireless/terrain`, three hosts stand on both sides of a 500 m hill. Whether a link crosses the hill, and where the hill is, can only be learned from the README and the coordinates. The canvas shows three icons on an empty background.

After this change, a terrain visualizer draws the ground of the physical environment under the network: the terrain in colors by elevation, with shading that makes the relief visible, and contour lines with their elevations. It also draws the outline of the area where the ground has data, and a color legend. It works with every `IGround`, because it uses only the queries of the contract.

## 2. Current implementation and evidence

- The ground of the physical environment is an `IGround` ([IGround.h](../../src/inet/environment/contract/IGround.h)). After C11 and C12 of the propagation plan it offers `getCoverage()` and returns NaN coordinates from `computeGroundProjection()` where it has no data.
- Canvas visualizers are simple modules derived from `VisualizerBase`, with a `...VisualizerBase` class for the parameters and a `...CanvasVisualizer` class for the figures, for example [PhysicalEnvironmentCanvasVisualizer](../../src/inet/visualizer/canvas/environment/PhysicalEnvironmentCanvasVisualizer.cc). They draw nothing without a GUI (`if (!hasGUI()) return;` in `initialize()`).
- `IntegratedCanvasVisualizer` holds one submodule for each visualizer. A visualizer that needs a special scene is a submodule with the default type `""`, which creates no module, as `geoMapVisualizer` is ([IntegratedCanvasVisualizer.ned](../../src/inet/visualizer/canvas/integrated/IntegratedCanvasVisualizer.ned)).
- The canvas projection ([CanvasProjection.h](../../src/inet/common/geometry/common/CanvasProjection.h)) maps a scene point to the canvas: an optional map projection, then a rotation, a scale and a translation. The view angle is a `@mutable` parameter of the scene visualizer, so the projection can change while the simulation runs.
- `cPixmapFigure` of OMNeT++ draws an RGBA pixel array, and every figure takes an affine transform. INET's [HeatMapFigure](../../src/inet/common/figures/HeatMapFigure.h) is an existing pixmap figure.
- The terrain example uses `Wgs84AnchoredGeographicCoordinateSystem`, whose scene is the plane that touches the Earth at one point. There the scene z of the ground falls below the altitude away from that point: by d²/2R, which is 8 m at 10 km and 785 m at 100 km.

## 3. Scope and acceptance criteria

In scope:

- A1. A canvas visualizer that draws the ground as an image of elevation colors, with optional shading, under all other figures.
- A2. Contour lines at a configurable interval, or at an automatic one, with every fifth line thicker and labeled with its elevation.
- A3. The outline of each region of the coverage, and a color legend.
- A4. A place in `IntegratedCanvasVisualizer` that creates no module by default, and the visualization switched on in the terrain example.
- A5. The sampling, the contour lines and the colors are functions without a module, covered by unit tests.

Out of scope (follow-ups):

- F1. A plot of the terrain profile of a link, with the line of sight, the Fresnel zone and the knife edges of the path loss model. It needs decisions that are open: how the visualizer learns the knife edges of a model, and where the plot is drawn.
- F2. Lines from the nodes down to the ground. In the default top view a vertical line projects to a point, so they show only in a tilted view.
- F3. An OSG visualizer of the terrain.
- F4. A mode for drawing over a street map of `GeoMapCanvasVisualizer`, such as shading only.

Acceptance: the debug build succeeds; the new unit tests pass; the earlier unit and module tests of the terrain series pass; the terrain example shows the terrain, the contour lines, the outline and the legend in Qtenv, checked by a screenshot under a virtual display; and the fingerprint entries of simulations that use `IntegratedCanvasVisualizer` are unchanged, because the new submodule is not created by default.

## 4. Proposed design and reasons

```mermaid
flowchart LR
    V["TerrainCanvasVisualizer<br/>(figures)"] --> B["TerrainVisualizerBase<br/>(parameters, sampling)"]
    B --> T["TerrainMap functions<br/>(raster, contours, colors)"]
    B -- "getCoverage(), computeGroundProjection()" --> G["IGround"]
    B -- "scene position to altitude (optional)" --> C["IGeographicCoordinateSystem"]
```

### 4.1 Decisions

| | Decision | Status | Reason |
| --- | --- | --- | --- |
| V1 | The visualizer uses only `IGround`: the coverage to find the area, and the projection to sample it. It does not cast the ground to `ElevationMapGround`. | settled | The maintainer extended the contract for this purpose (D17, D18 of the propagation plan). A cast would tie the visualizer to one implementation. |
| V2 | The area drawn is the bounding box of the finite regions of the coverage, or, for a ground without bounds, the box of the physical environment (`spaceMin`, `spaceMax`) if that is finite; otherwise the visualizer reports an error. The parameters `areaMinX`, `areaMinY`, `areaMaxX` and `areaMaxY` (NaN by default) replace one side of this area each. The outline of the coverage is cut to the area drawn. | settled | The data decides the area by default, and none of the image lies outside the data when a single file is loaded. The maintainer added the parameters, so that a part of a large map can be drawn in detail; without the cut, the outline would extend beyond the image, and with the edges of the area added it would show a false edge of the data. Several files with a gap between them leave transparent pixels in the gap, because the projection is NaN there. |
| V3 | The area is sampled once, at initialization, `imageResolution` apart (a distance; NaN by default), or, by default, with `imageSize` samples (512) along its longer side. More than `maxImageSize` samples (2048) along a side is an error that gives the number of samples and the parameters that reduce it. A sample whose projection is NaN is transparent. | settled | The ground is static. 512 × 512 samples are about 0.3 s of projections of `ElevationMapGround`, paid only with a GUI. A resolution in meters suits a user who knows the data; the limit catches a resolution that would delay every start for minutes. The maintainer chose an error over a warning, because a warning goes unnoticed in a GUI. A grid finer than the data shows the bilinear surface of the ground. |
| V4 | The elevation that the colors and the contour lines show is the altitude from the coordinate system module, if one exists, and otherwise the scene z of the ground. | settled | Under the anchored coordinate system, scene z contains the curvature of the Earth (section 2). Contour lines of scene z would be circles around the origin of the scene on a large map. With `FlatGround` and no coordinate system, the scene z is the elevation. |
| V5 | Colors are hypsometric tints, from green through tan and brown to white, between the lowest and the highest sample, or between the configured `minElevation` and `maxElevation`. Shading is the brightness of a surface lit from the north-west at 45°, computed from the slope between neighboring samples. | settled | These are the conventions of topographic maps. The light comes from the direction of the scene's negative x and negative y, which is the top left of the canvas in the default view. |
| V6 | Contour lines come from the same samples, by marching squares, and are joined into polylines. The automatic interval is 1, 2 or 5 times a power of ten, chosen so that there are about 10 lines. Every fifth line is thicker and labeled. Each point is projected with the canvas projection, in the plane of the image (V7). | settled | A projection of scene points keeps the lines in register with the image in every view angle. The maintainer kept one label for each index line, in its middle: more labels would add noise. |
| V7 | The image is one `cPixmapFigure`, placed by an affine transform at the scene z of the lowest sample. The contour lines and the outline of the coverage are drawn in the same plane, so the three are one flat map, which tilts as a whole in a tilted view. | settled | The maintainer rejected the proposal of revision 1, which drew the contour lines at the height of the ground: in a tilted view they drifted away from the colors of the flat image, which misleads, and a user cannot turn the view with the mouse to see why. A pixmap can only be flat; a relief in 3D is the task of an OSG or VSG visualizer. The network nodes keep their heights, so in a tilted view a node on a hill appears above the map, shifted from its place; lines from the nodes down to the map would show it (F2). With the map projection of `GeoMapCanvasVisualizer`, the transform is an approximation. |
| V8 | The figures are rebuilt when the canvas projection changes. | settled | The view angle is `@mutable`. The visualizer compares the canvas points of four reference points with the ones of the last drawing, in `refreshDisplay()`. One transform for a group of all figures would be cheaper, but a transform also scales and skews the width of lines, so the contour lines would vanish at a small scale. |
| V9 | `IntegratedCanvasVisualizer` gets the submodule `terrainVisualizer: <default("")> like ITerrainVisualizer if typename != ""`. | settled | No existing network changes, and the figures of a terrain visualizer would be a single color over `FlatGround`. The user selects `TerrainCanvasVisualizer` where a ground with terrain exists. |

### 4.2 The functions (T1)

`src/inet/visualizer/util/TerrainMap.{h,cc}` holds plain functions, so that unit tests can call them with a test ground:

- `createTerrainRaster(areaMin, areaMax, step)` returns a `TerrainRaster` without samples: the size of the grid, the corner of the area and the steps, so that the caller can check the number of samples first (V3). `sampleTerrainRaster(raster, ground, coordinateSystem)` then fills in the elevation of each sample (V4) and its scene z. A missing sample is NaN in both.
- `computeContourLines(raster, level)` returns the polylines of one level, as scene points (V6). A cell with a NaN corner contributes no line.
- `computeContourInterval(minElevation, maxElevation)` returns the automatic interval of V6.
- `computeTerrainColor(elevation, minElevation, maxElevation)` returns the tint of V5, and `computeHillshade(raster, column, row)` the brightness factor of a sample.
- `clipOutline(polygon, areaMin, areaMax)` returns the parts of the outline of a polygon in a rectangle, as polylines, without the edges of the rectangle (V2).

### 4.3 The modules (T2)

- `ITerrainVisualizer` in `inet.visualizer.contract`.
- `TerrainVisualizerBase` (`inet.visualizer.base`) reads the parameters, finds the physical environment and the optional coordinate system, finds the area (V2), and samples the raster (V3) at `INITSTAGE_LAST`, when the ground has loaded its files.
- `TerrainCanvasVisualizer` (`inet.visualizer.canvas.environment`) builds a group figure below the submodules layer, with a configurable `zIndex` (default −8, above the street map of `GeoMapCanvasVisualizer` at −16 and below the physical objects at 0). The group contains the image, the contour lines and labels, the outline and the legend. Each part has its own `display...` parameter.

Parameters: `physicalEnvironmentModule`, `coordinateSystemModule`, `displayTerrain`, `displayHillshading`, `displayContourLines`, `displayCoverage`, `displayLegend`, `areaMinX`, `areaMinY`, `areaMaxX`, `areaMaxY`, `imageResolution`, `imageSize`, `maxImageSize`, `minElevation`, `maxElevation`, `opacity`, `contourInterval`, `contourLineColor`, `zIndex`.

### 4.4 Reuse considered

`HeatMapFigure` keeps a heat value for each pixel and fades it over time, which a static image does not need; a plain `cPixmapFigure` is used. `PlotFigure` and `HeatMapPlotFigure` draw charts with axes in canvas units, not scene positions. The marching squares and the color ramp have no existing implementation in INET.

## 5. Affected components and compatibility

New files under `src/inet/visualizer/util/`, `src/inet/visualizer/base/`, `src/inet/visualizer/canvas/environment/` and `src/inet/visualizer/contract/`. Changed: `IntegratedCanvasVisualizer.ned` (one submodule that is not created by default), the terrain example, the users guide chapter on visualization, and a release note under `doc/whatsnew/compatible/`. No path of the [seal registry](../../doc/project/audit/seal-list.md) is touched. Nothing breaks: the new submodule has no type by default, and no simulated value depends on a visualizer ([AR-ORG-VIS-SPLIT](../../doc/project/rule/architecture.md#ar-org-vis-split)).

## 6. Commits

The group label is `terrain-visualizer`.

| Commit and proposed subject | Dependencies |
| --- | --- |
| T1: `visualizer: add: terrain raster, contour lines and elevation colors` | C11, C12 of the propagation plan |
| T2: `visualizer: add: TerrainCanvasVisualizer, canvas visualization of the terrain` | T1 |
| T3: `examples: change: show the terrain in the terrain example` | T2 |

T1 tests: `tests/unit/TerrainMap_Raster_1.test` (a test ground with a known surface and a hole; the raster's size, steps, elevations, and NaN in the hole), `TerrainMap_Contours_1.test` (a pyramid; the closed line of a level, and no line through the NaN cell), `TerrainMap_Colors_1.test` (the tints at the ends and the middle of the ramp, the automatic interval for a few ranges, the shading of a flat and of a sloped surface), `TerrainMap_Outline_1.test` (squares inside, across and outside a rectangle; the parts of their outlines, with no edge of the rectangle added).

T2 has no automated test of its figures: without a GUI, `initialize()` returns before it reads any parameter, like every canvas visualizer, so the module test runner cannot reach the drawing code. It is checked by the screenshot of section 7.

T3 sets `*.visualizer.terrainVisualizer.typename = "TerrainCanvasVisualizer"` in the `[General]` section of the example and adds an `IntegratedCanvasVisualizer` to its network.

## 7. Verification

- The debug build, and the unit tests `TerrainMap_*`.
- The unit and module tests of the propagation plan, unchanged.
- A screenshot of each of two views of the example in Qtenv under Xvfb: the default top view, and an isometric one set by the view angle. Expected: the colored hill with its shading, the contour lines at the automatic interval, the outline of the grid, and the legend; in the isometric view, contour lines that rise with the hill.
- `check-architecture.sh src/inet/visualizer` and `whatsnew.py check`.
- The fingerprint entries of a few simulations that use `IntegratedCanvasVisualizer`, expected unchanged.

The screenshots cannot show that the colors are right at every pixel; the unit tests cover the colors and the contour lines.

## 8. Risks and unresolved decisions

- V2 to V9 were decided on 2026-12-17 (revision 3).
- Sampling cost at initialization in a GUI run: about 0.3 s for the default size. A user who sets a large `imageSize` pays for it at every start.
- In a tilted view the map is flat, and the nodes stand above it (V7). With the map projection, the image is an approximation.

## 9. Implementation record (revision 2)

T1 to T3 are on the branch `topic/terrain-radio-propagation`, after C11 and C12 of the propagation plan, with the subjects of section 6. Nothing is pushed.

### 9.1 Differences from revision 1

- `IntegratedMultiCanvasVisualizer` also gets the visualizer, as a vector `terrainVisualizer[numTerrainVisualizers]` with the default size 0, in the way it holds the geographic visualizers. Revision 1 named only `IntegratedCanvasVisualizer`.
- The shading factor of V5 is 0.3 + 0.7 × the illumination relative to level ground, so that level ground keeps its color, a slope that faces away from the light darkens it down to 0.3 times, and a slope that faces the light brightens it by up to 1.29 times (clipped at white), for a slope that faces the light squarely.
- Contour lines are 0.8 pixels wide at 60 % opacity, index lines 1.6 pixels at 90 %, independent of the zoom. An index line gets its label in its middle point if it has at least 8 points, so that short loops stay unlabeled.
- The legend is a bar of 64 colors right of the image, 60 % of its height, with labels at the top, the middle and the bottom. It is drawn only with the image.
- `contourInterval` that is not positive is an error. An area where the ground has no data at all is an error, because nothing could be drawn and the range of the colors would be undefined.

### 9.2 What was executed and what it gave

A replay built each of T1 to T3 in debug mode: after each, the 22 unit tests (the 19 of the propagation series and the three `TerrainMap_*`) and the 12 module tests of the series pass. At the tip, the six configurations of the example exit normally, and their received powers are identical, line by line, to the ones before C11, so adding the visualizer to the example changes nothing in Cmdenv. The 95 fingerprint entries under `examples/mobility`, `showcases/wireless/pathloss`, `tutorials/wireless` and `showcases/visualizer` pass unchanged; the last directory holds the networks of `IntegratedCanvasVisualizer`, whose new submodule is not created. `check-architecture.sh` passes for the three new directories of the visualizer, and `whatsnew.py check` passes.

The screenshots of section 7 were taken with Qtenv under Xvfb, with the view scaled to 0.07 (top view) and 0.05 (isometric) through the `viewScale` parameter of the scene visualizer, given on the command line. In the top view, the host on Janos-hegy stands on the white summit, the two others in green valleys; the scale runs from 141 m to 533 m; the contour lines are 50 m apart, with labels on the 250 m and 500 m lines; the dashed outline runs along the edge of the image. In the isometric view, the image is a flat parallelogram, and the contour lines rise with the hill, offset from the colors of the image as V7 describes.

### 9.3 What was not verified

- The release build, and a build with OSG.
- A combination with the map projection of `GeoMapCanvasVisualizer` (V7 calls the image an approximation there).
- A change of the view angle during a running simulation (V8): the screenshots set the view at the start.
- The cost of the sampling with a large SRTM tile; the example grid has 145 × 109 samples.

### 9.4 For the maintainer

- The proposed decisions V2 to V9, and the details of section 9.1.
- In a tilted view, the image and the contour lines do not coincide (V7). If this is confusing, an alternative is to draw only the contour lines in a tilted view.
- The example draws the map at one canvas unit per meter, so Qtenv shows a corner of it until the user zooms out; the example could set a `viewScale` instead.

Decided in revision 3: all three items (section 10).

## 10. Decisions and implementation record (revision 3)

### 10.1 What the maintainer decided

On 2026-12-17 the maintainer went through the open decisions one by one. V4, V5, V6, V8 and V9 were confirmed as proposed; V6 without more labels on the index lines. V2, V3 and V7 changed, as section 4.1 now states: four optional parameters of the area, with the outline cut to it; a resolution in meters and an error above `maxImageSize`; and one plane for the image, the contour lines and the outline. The details of section 9.1 were approved: the legend as it is, and an error for a contour interval that is not positive and for an area without data.

The example now opens with the whole map in view: `viewScale = "0.07 0.07"` for the scene visualizer, and a background of 633 × 701 units, the size of the map at that scale (the coverage is 9046 m × 10013 m), so the image covers the background exactly. The network-level modules keep their column at the left edge, 100 units apart, over the map, and the legend lies right of the background. A first version shifted the map right of the module column with `viewTranslation = "120 0"`, on a background of 870 × 730 units that also held the legend; the maintainer accepted it from a screenshot, and after running it in Qtenv preferred the map to cover the whole background.

The changes are folded into T1, T2 and T3 rather than added as new commits, because nobody has reviewed the three commits yet; C11 and C12 of the propagation plan stay separate commits.

### 10.2 What was executed and what it gave

- The debug build, and 23 unit tests: the 19 of the propagation series and the four `TerrainMap_*`, including the new `TerrainMap_Outline_1`. All pass.
- Screenshots of the example in Qtenv under Xvfb, with a copy of the Qtenv settings in which the saved zoom of this network is removed: the top view shows the whole map at zoom 1, covering the background, with the module column, the hosts on their places, the contour lines, the outline, and the legend right of the background; the isometric view shows the map tilted as one, with the contour lines on the colors, and the host on the hill above the map; a drawn area from x = -1000 m to 4000 m and y = 3000 m to 8000 m at 10 m shows the transparent strip without data, the edge of the coverage as one dashed line at x = 0, and no line along the other edges of the area; a resolution of 1 m stops the initialization with "The image of the terrain would have 9046 x 10013 samples at the imageResolution of 1 m, more than maxImageSize = 2048 along a side: increase imageResolution, draw a smaller area (areaMinX, areaMinY, areaMaxX, areaMaxY), or raise maxImageSize".
- The tree at the tip of the branch is identical to the one before the fixups were folded in.

A replay built each of the rewritten T1, T2 and T3 in debug mode: after each, the 23 unit tests and the 12 module tests of the two series pass. At the tip, the six configurations of the example exit normally, and their received powers are identical to the ones of revision 2, which were identical to the ones before C11: the new view of the example changes nothing in Cmdenv. C10, whose rewritten commit changes only the README, was not built again; the commits between it and T1 differ from their earlier versions only by that README. `check-commits.sh`, `whatsnew.py check` and `check-architecture.sh` for the directories of the visualizer pass at the tip.

### 10.3 What was not verified

- As in section 9.3: the release build, the map projection, a change of the view during a run, and a large SRTM tile.
- Qtenv keeps the zoom of each network in the user's `.qtenvrc`. A user who zoomed out on the earlier version of the example sees the new one small until the zoom is reset to 1.
