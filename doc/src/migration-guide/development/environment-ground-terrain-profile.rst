Implementing ``IGround``
~~~~~~~~~~~~~~~~~~~~~~~~

:cpp:`IGround` has a new pure virtual method, which the path loss models that account for the terrain call for each reception:

.. code-block:: c++

   virtual TerrainProfile computeTerrainProfile(const Coord& start, const Coord& end) const = 0;

An :cpp:`IGround` implementation outside INET no longer compiles until it overrides this method. The result describes the terrain under the straight scene line between the two positions; :cpp:`TerrainProfile` documents each of its fields, and :cpp:`FlatGround` shows the smallest implementation. Three points need care:

- The samples hold the distance along the ground and the elevation of the terrain above the reference surface of the ground, which is the surface of zero altitude for a georeferenced ground. They do not hold scene coordinates.
- ``referenceSurfaceRadius`` is infinite when the elevations are measured from a plane, and the radius of the Earth when they are measured from its surface. The caller applies the curvature.
- The terrain is taken to be linear between two consecutive samples, so the spacing of the samples must follow the terrain data.

A ground that cannot supply a profile throws a :cpp:`cRuntimeError` from the method, as :cpp:`OsgEarthGround` does. A simulation that selects a terrain path loss model over such a ground then stops with that error.
