//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#ifndef __INET_TERRAINVISUALIZERBASE_H
#define __INET_TERRAINVISUALIZERBASE_H

#include "inet/common/geometry/common/GeographicCoordinateSystem.h"
#include "inet/environment/contract/IPhysicalEnvironment.h"
#include "inet/visualizer/base/VisualizerBase.h"
#include "inet/visualizer/util/TerrainMap.h"

namespace inet {

namespace visualizer {

class INET_API TerrainVisualizerBase : public VisualizerBase
{
  protected:
    /**
     * The contour lines of one elevation.
     */
    class INET_API ContourLevel
    {
      public:
        double elevation = NaN;
        bool isIndex = false; // every fifth level is drawn thicker and labeled
        std::vector<std::vector<Coord>> lines;
    };

  protected:
    /** @name Parameters */
    //@{
    const physicalenvironment::IPhysicalEnvironment *physicalEnvironment = nullptr;
    const IGeographicCoordinateSystem *coordinateSystem = nullptr;
    bool displayTerrain = false;
    bool displayHillshading = false;
    bool displayContourLines = false;
    bool displayCoverage = false;
    bool displayLegend = false;
    int imageSize = -1;
    int maxImageSize = -1;
    double opacity = NaN;
    cFigure::Color contourLineColor;
    //@}

    /** @name Internal state */
    //@{
    TerrainRaster raster;
    double lowestSceneZ = NaN; // the lowest scene z of the samples, the plane of the image
    double colorMinElevation = NaN; // the elevation of the first color of the scale
    double colorMaxElevation = NaN; // the elevation of the last color of the scale
    std::vector<ContourLevel> contourLevels;
    //@}

  protected:
    virtual void initialize(int stage) override;

    /**
     * Returns the area to sample: the automatic area, with the sides that the parameters
     * give replaced.
     */
    virtual void computeArea(Coord& areaMin, Coord& areaMax) const;

    /**
     * Returns the bounding box of the coverage of the ground, or the space of the physical
     * environment for a ground without bounds.
     */
    virtual void computeAutomaticArea(Coord& areaMin, Coord& areaMax) const;

    /**
     * Returns the distance of two samples in the given area.
     */
    virtual double computeImageResolution(const Coord& areaMin, const Coord& areaMax) const;
    virtual void computeContourLevels();
};

} // namespace visualizer

} // namespace inet

#endif
