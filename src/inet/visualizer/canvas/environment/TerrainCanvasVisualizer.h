//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#ifndef __INET_TERRAINCANVASVISUALIZER_H
#define __INET_TERRAINCANVASVISUALIZER_H

#include "inet/common/geometry/common/CanvasProjection.h"
#include "inet/visualizer/base/TerrainVisualizerBase.h"

namespace inet {

namespace visualizer {

class INET_API TerrainCanvasVisualizer : public TerrainVisualizerBase
{
  protected:
    /** @name Parameters */
    //@{
    double zIndex = NaN;
    //@}

    /** @name Internal state */
    //@{
    const CanvasProjection *canvasProjection = nullptr;
    // the canvas points of the scene origin and of the three unit vectors at the last
    // drawing, which tell whether the projection has changed since
    mutable std::vector<cFigure::Point> lastReferencePoints;
    //@}

    /** @name Graphics */
    //@{
    cGroupFigure *terrainLayer = nullptr;
    cPixmapFigure *imageFigure = nullptr;
    cGroupFigure *contourLayer = nullptr;
    cGroupFigure *coverageLayer = nullptr;
    cGroupFigure *legendLayer = nullptr;
    //@}

  protected:
    virtual void initialize(int stage) override;
    virtual void refreshDisplay() const override;

    virtual cFigure::Pixmap createTerrainPixmap() const;
    virtual void placeImage() const;
    virtual void drawContourLines() const;
    virtual void drawCoverage() const;
    virtual void drawLegend() const;
    virtual cFigure::Rectangle computeImageBounds() const;
};

} // namespace visualizer

} // namespace inet

#endif
