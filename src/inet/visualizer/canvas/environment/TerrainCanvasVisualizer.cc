//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#include "inet/visualizer/canvas/environment/TerrainCanvasVisualizer.h"

#include <algorithm>
#include <cmath>

namespace inet {

namespace visualizer {

Define_Module(TerrainCanvasVisualizer);

static void removeFigures(cGroupFigure *group)
{
    while (group->getNumFigures() > 0)
        delete group->removeFigure(0);
}

void TerrainCanvasVisualizer::initialize(int stage)
{
    TerrainVisualizerBase::initialize(stage);
    if (!hasGUI()) return;
    if (stage == INITSTAGE_LOCAL) {
        zIndex = par("zIndex");
        cCanvas *canvas = visualizationTargetModule->getCanvas();
        canvasProjection = CanvasProjection::getCanvasProjection(canvas);
        terrainLayer = new cGroupFigure("terrainLayer");
        terrainLayer->setZIndex(zIndex);
        terrainLayer->insertBelow(canvas->getSubmodulesLayer());
        contourLayer = new cGroupFigure("contourLayer");
        coverageLayer = new cGroupFigure("coverageLayer");
        legendLayer = new cGroupFigure("legendLayer");
    }
    else if (stage == INITSTAGE_LAST) {
        if (raster.elevations.empty())
            return; // nothing to draw
        if (displayTerrain) {
            imageFigure = new cPixmapFigure("terrain");
            imageFigure->setTooltip("Terrain elevation");
            imageFigure->setTags((std::string("terrain ") + tags).c_str());
            imageFigure->setPixmap(createTerrainPixmap());
            imageFigure->setPosition(cFigure::Point(0, 0));
            imageFigure->setAnchor(cFigure::ANCHOR_NW);
            imageFigure->setWidth(raster.numColumns);
            imageFigure->setHeight(raster.numRows);
            imageFigure->setInterpolation(cFigure::INTERPOLATION_FAST);
            terrainLayer->addFigure(imageFigure);
        }
        terrainLayer->addFigure(coverageLayer);
        terrainLayer->addFigure(contourLayer);
        terrainLayer->addFigure(legendLayer);
    }
}

void TerrainCanvasVisualizer::refreshDisplay() const
{
    TerrainVisualizerBase::refreshDisplay();
    if (terrainLayer == nullptr || raster.elevations.empty())
        return;
    // redraw only when the view has changed, because the projection of the contour lines
    // takes a while
    std::vector<cFigure::Point> referencePoints = {
        canvasProjection->computeCanvasPoint(Coord(0, 0, 0)),
        canvasProjection->computeCanvasPoint(Coord(1, 0, 0)),
        canvasProjection->computeCanvasPoint(Coord(0, 1, 0)),
        canvasProjection->computeCanvasPoint(Coord(0, 0, 1)),
    };
    if (referencePoints == lastReferencePoints)
        return;
    lastReferencePoints = referencePoints;
    if (imageFigure != nullptr)
        placeImage();
    if (displayContourLines)
        drawContourLines();
    if (displayCoverage)
        drawCoverage();
    if (displayTerrain && displayLegend)
        drawLegend();
}

cFigure::Pixmap TerrainCanvasVisualizer::createTerrainPixmap() const
{
    cFigure::Pixmap pixmap(raster.numColumns, raster.numRows);
    for (int row = 0; row < raster.numRows; row++) {
        for (int column = 0; column < raster.numColumns; column++) {
            double elevation = raster.getElevation(column, row);
            if (std::isnan(elevation)) {
                pixmap.pixel(column, row) = cFigure::RGBA(0, 0, 0, 0);
                continue;
            }
            cFigure::Color color = computeTerrainColor(elevation, colorMinElevation, colorMaxElevation);
            if (displayHillshading) {
                double factor = computeHillshade(raster, column, row);
                color.red = (uint8_t)std::min(255.0, std::round(color.red * factor));
                color.green = (uint8_t)std::min(255.0, std::round(color.green * factor));
                color.blue = (uint8_t)std::min(255.0, std::round(color.blue * factor));
            }
            pixmap.pixel(column, row) = cFigure::RGBA(color, opacity);
        }
    }
    return pixmap;
}

void TerrainCanvasVisualizer::placeImage() const
{
    // The image is a plane at the lowest scene z of the samples. A plane maps to the canvas
    // by an affine transform, which three corners of the area determine: the pixel (u, v) of
    // the image is at the scene position areaMin + (u * stepX, v * stepY).
    double width = raster.numColumns * raster.stepX;
    double height = raster.numRows * raster.stepY;
    cFigure::Point origin = canvasProjection->computeCanvasPoint(Coord(raster.areaMin.x, raster.areaMin.y, lowestSceneZ));
    cFigure::Point xEnd = canvasProjection->computeCanvasPoint(Coord(raster.areaMin.x + width, raster.areaMin.y, lowestSceneZ));
    cFigure::Point yEnd = canvasProjection->computeCanvasPoint(Coord(raster.areaMin.x, raster.areaMin.y + height, lowestSceneZ));
    cFigure::Transform transform((xEnd.x - origin.x) / raster.numColumns, (xEnd.y - origin.y) / raster.numColumns,
            (yEnd.x - origin.x) / raster.numRows, (yEnd.y - origin.y) / raster.numRows, origin.x, origin.y);
    imageFigure->setTransform(transform);
}

void TerrainCanvasVisualizer::drawContourLines() const
{
    removeFigures(contourLayer);
    std::string figureTags = std::string("terrain contour_line ") + tags;
    for (auto& level : contourLevels) {
        char label[32];
        snprintf(label, sizeof(label), "%g m", level.elevation);
        for (auto& line : level.lines) {
            if (line.size() < 2)
                continue;
            // in the plane of the image, so that the map stays in register in a tilted view
            std::vector<cFigure::Point> points;
            for (auto& position : line)
                points.push_back(canvasProjection->computeCanvasPoint(Coord(position.x, position.y, lowestSceneZ)));
            auto figure = new cPolylineFigure("contourLine");
            figure->setPoints(points);
            figure->setLineColor(contourLineColor);
            figure->setLineWidth(level.isIndex ? 1.6 : 0.8);
            figure->setLineOpacity(level.isIndex ? 0.9 : 0.6);
            figure->setZoomLineWidth(false);
            figure->setTooltip(label);
            figure->setTags(figureTags.c_str());
            contourLayer->addFigure(figure);
            // an index line long enough to carry it gets its elevation in the middle
            if (level.isIndex && line.size() >= 8) {
                auto labelFigure = new cLabelFigure("contourLabel");
                labelFigure->setText(label);
                labelFigure->setPosition(points[points.size() / 2]);
                labelFigure->setAnchor(cFigure::ANCHOR_CENTER);
                labelFigure->setColor(contourLineColor);
                labelFigure->setTags(figureTags.c_str());
                contourLayer->addFigure(labelFigure);
            }
        }
    }
}

void TerrainCanvasVisualizer::drawCoverage() const
{
    removeFigures(coverageLayer);
    std::string figureTags = std::string("terrain coverage ") + tags;
    for (auto& region : physicalEnvironment->getGround()->getCoverage()) {
        bool bounded = true;
        for (auto& point : region.getPoints())
            bounded = bounded && std::isfinite(point.x) && std::isfinite(point.y);
        if (!bounded)
            continue; // a ground without bounds has no outline
        // only the part of the outline in the area of the image, which may be smaller than the coverage
        for (auto& polyline : clipOutline(region.getPoints(), raster.areaMin, raster.getAreaMax())) {
            std::vector<cFigure::Point> points;
            for (auto& point : polyline)
                points.push_back(canvasProjection->computeCanvasPoint(Coord(point.x, point.y, lowestSceneZ)));
            auto figure = new cPolylineFigure("coverage");
            figure->setPoints(points);
            figure->setLineColor(cFigure::GREY);
            figure->setLineStyle(cFigure::LINE_DASHED);
            figure->setZoomLineWidth(false);
            figure->setTooltip("Edge of the elevation data");
            figure->setTags(figureTags.c_str());
            coverageLayer->addFigure(figure);
        }
    }
}

cFigure::Rectangle TerrainCanvasVisualizer::computeImageBounds() const
{
    double width = raster.numColumns * raster.stepX;
    double height = raster.numRows * raster.stepY;
    double minX = INFINITY, minY = INFINITY, maxX = -INFINITY, maxY = -INFINITY;
    for (double fx : { 0.0, 1.0 }) {
        for (double fy : { 0.0, 1.0 }) {
            cFigure::Point point = canvasProjection->computeCanvasPoint(Coord(raster.areaMin.x + fx * width, raster.areaMin.y + fy * height, lowestSceneZ));
            minX = std::min(minX, point.x);
            minY = std::min(minY, point.y);
            maxX = std::max(maxX, point.x);
            maxY = std::max(maxY, point.y);
        }
    }
    return cFigure::Rectangle(minX, minY, maxX - minX, maxY - minY);
}

void TerrainCanvasVisualizer::drawLegend() const
{
    removeFigures(legendLayer);
    // a vertical bar of the colors, right of the image, at 60% of its height
    cFigure::Rectangle bounds = computeImageBounds();
    double barWidth = std::max(bounds.width, bounds.height) * 0.025;
    double barHeight = bounds.height * 0.6;
    cFigure::Point barPosition(bounds.x + bounds.width + barWidth, bounds.y + bounds.height * 0.2);
    std::string figureTags = std::string("terrain legend ") + tags;
    const int numColors = 64;
    cFigure::Pixmap pixmap(1, numColors);
    for (int i = 0; i < numColors; i++) {
        // the top of the bar is the highest elevation
        double elevation = colorMaxElevation - (colorMaxElevation - colorMinElevation) * (i + 0.5) / numColors;
        pixmap.pixel(0, i) = cFigure::RGBA(computeTerrainColor(elevation, colorMinElevation, colorMaxElevation), 1);
    }
    auto barFigure = new cPixmapFigure("legendColors");
    barFigure->setPixmap(pixmap);
    barFigure->setPosition(barPosition);
    barFigure->setAnchor(cFigure::ANCHOR_NW);
    barFigure->setWidth(barWidth);
    barFigure->setHeight(barHeight);
    barFigure->setInterpolation(cFigure::INTERPOLATION_FAST);
    barFigure->setTooltip("Elevation scale");
    barFigure->setTags(figureTags.c_str());
    legendLayer->addFigure(barFigure);
    auto frameFigure = new cRectangleFigure("legendFrame");
    frameFigure->setBounds(cFigure::Rectangle(barPosition.x, barPosition.y, barWidth, barHeight));
    frameFigure->setLineColor(cFigure::GREY);
    frameFigure->setZoomLineWidth(false);
    frameFigure->setTags(figureTags.c_str());
    legendLayer->addFigure(frameFigure);
    // labels at the top, in the middle and at the bottom
    for (double fraction : { 0.0, 0.5, 1.0 }) {
        double elevation = colorMaxElevation - (colorMaxElevation - colorMinElevation) * fraction;
        char text[32];
        snprintf(text, sizeof(text), "%.0f m", elevation);
        auto labelFigure = new cLabelFigure("legendLabel");
        labelFigure->setText(text);
        labelFigure->setPosition(cFigure::Point(barPosition.x + barWidth * 1.3, barPosition.y + barHeight * fraction));
        labelFigure->setAnchor(cFigure::ANCHOR_W);
        labelFigure->setTags(figureTags.c_str());
        legendLayer->addFigure(labelFigure);
    }
}

} // namespace visualizer

} // namespace inet
