Implementing ``IGround``
~~~~~~~~~~~~~~~~~~~~~~~~

:cpp:`IGround` has two new pure virtual methods. The path loss models that account for the terrain call the first for each reception, and the terrain visualizer calls the second to find the area to draw:

.. code-block:: c++

   virtual TerrainProfile computeTerrainProfile(const Coord& start, const Coord& end) const = 0;
   virtual const std::vector<Polygon>& getCoverage() const = 0;

An :cpp:`IGround` implementation outside INET no longer compiles until it overrides both methods.

For the profile: The result describes the terrain under the straight scene line between the two positions; :cpp:`TerrainProfile` documents each of its fields, and :cpp:`FlatGround` shows the smallest implementation. Three points need care:

- The samples hold the distance along the ground and the elevation of the terrain above the reference surface of the ground, which is the surface of zero altitude for a georeferenced ground. They do not hold scene coordinates.
- ``referenceSurfaceRadius`` is infinite when the elevations are measured from a plane, and the radius of the Earth when they are measured from its surface. The caller applies the curvature.
- The terrain is taken to be linear between two consecutive samples, so the spacing of the samples must follow the terrain data.

A ground that cannot supply a profile throws a :cpp:`cRuntimeError` from the method, as :cpp:`OsgEarthGround` does. A simulation that selects a terrain path loss model over such a ground then stops with that error.

:cpp:`getCoverage()` returns the regions where the ground may have data, as polygons in the x-y plane of the scene, with z coordinates of 0. A ground that has data everywhere, or that cannot tell where it has data, returns one rectangle whose corners have infinite x and y coordinates, as :cpp:`FlatGround` and :cpp:`OsgEarthGround` do. The method returns a reference, so the implementation keeps the list, typically computed once at initialization.

Where a ground has no data, :cpp:`computeGroundProjection()` and :cpp:`computeGroundNormal()` return a coordinate whose components are NaN (:cpp:`Coord::NIL`); they must not throw, because a caller that samples near the edge of the coverage cannot tell from the polygons alone on which side of the edge a point falls. Code that calls these methods checks the result with :cpp:`Coord::isUnspecified()`, as :cpp:`VehicleMobility` and :cpp:`TwoRayGroundReflection` do.
