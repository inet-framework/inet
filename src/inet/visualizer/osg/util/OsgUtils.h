//
// Copyright (C) 2006-2015 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#ifndef __INET_OSGUTILS_H
#define __INET_OSGUTILS_H

#include "inet/common/geometry/common/Coord.h"
#include "inet/common/geometry/common/Quaternion.h"

#include <omnetpp/osgutil.h>

#include <osg/AutoTransform>
#include <osg/Geode>
#include <osg/Geometry>
#include <osg/Group>
#include <osg/Material>
#include <osg/PositionAttitudeTransform>
#include <osg/ShapeDrawable>
#include <osg/Texture2D>
#include <osgText/Text>

namespace inet {

namespace osg {

using namespace ::osg;

inline Vec3d toVec3d(const Coord& coord) { return Vec3d(coord.x, coord.y, coord.z); }
inline Coord toCoord(const Vec3d& vec3d) { return Coord(vec3d.x(), vec3d.y(), vec3d.z()); }

INET_API Vec3Array *createCircleVertices(const Coord& center, double radius, int polygonSize);
INET_API Vec3Array *createAnnulusVertices(const Coord& center, double outerRadius, double innerRadius, int polygonSize);

INET_API Geometry *createLineGeometry(const Coord& start, const Coord& end);
INET_API Geometry *createArrowheadGeometry(const Coord& start, const Coord& end, double width, double height);
INET_API Geometry *createPolylineGeometry(const std::vector<Coord>& coords);
INET_API Geometry *createCircleGeometry(const Coord& center, double radius, int polygonSize);
INET_API Geometry *createAnnulusGeometry(const Coord& center, double outerRadius, double innerRadius, int polygonSize);
INET_API Geometry *createQuadGeometry(const Coord& start, const Coord& end);
INET_API Geometry *createPolygonGeometry(const std::vector<Coord>& points, const Coord& translation = Coord::ZERO);

INET_API Node *createArrowhead(const Coord& start, const Coord& end, double width = 10.0, double height = 20.0);
INET_API Node *createLine(const Coord& start, const Coord& end, cFigure::Arrowhead startArrowhead, cFigure::Arrowhead endArrowhead);
INET_API Node *createPolyline(const std::vector<Coord>& coords, cFigure::Arrowhead startArrowhead, cFigure::Arrowhead endArrowhead);
INET_API osgText::Text *createText(const char *string, const Coord& position, const cFigure::Color& color);

INET_API AutoTransform *createAutoTransform(Drawable *drawable, AutoTransform::AutoRotateMode mode, bool autoScaleToScreen, const Coord& position = Coord::ZERO);
INET_API PositionAttitudeTransform *createPositionAttitudeTransform(const Coord& position, const Quaternion& orientation);

INET_API std::string resolveImageResource(const char *imageName, cComponent *context = nullptr);
INET_API Image *createImage(const char *fileName);
INET_API Image *createImageFromResource(const char *imageName);
INET_API Texture2D *createTexture(const char *name, bool repeat);
INET_API Texture2D *createTextureFromResource(const char *imageName, bool repeat);

INET_API StateSet *createStateSet(const cFigure::Color& color, double opacity, bool cullBackFace = true);
INET_API StateSet *createLineStateSet(const cFigure::Color& color, const cFigure::LineStyle& style, double width, bool overlay = false);

// TODO move to separate file, recreate node similar to omnetpp figures as a set of basic building blocks
class INET_API LineNode : public Group
{
  protected:
    double lineWidth;
    cFigure::Arrowhead startArrowhead;
    cFigure::Arrowhead endArrowhead;

  protected:
    Geode *getLineGeode() { return static_cast<Geode *>(getChild(0)); }
    Geode *getStartArrowheadGeode() { return static_cast<Geode *>(getStartArrowheadAutoTransform()->getChild(0)); }
    Geode *getEndArrowheadGeode() { return static_cast<Geode *>(getEndArrowheadAutoTransform()->getChild(0)); }

    Geometry *getLineGeometry() { return static_cast<Geometry *>(getLineGeode()->getDrawable(0)); }
    Geometry *getStartArrowheadGeometry() { return static_cast<Geometry *>(getStartArrowheadGeode()->getDrawable(0)); }
    Geometry *getEndArrowheadGeometry() { return static_cast<Geometry *>(getEndArrowheadGeode()->getDrawable(0)); }

    AutoTransform *getStartArrowheadAutoTransform() { return static_cast<AutoTransform *>(getChild(1)); }
    AutoTransform *getEndArrowheadAutoTransform() { return static_cast<AutoTransform *>(getChild(startArrowhead ? 2 : 1)); }

  public:
    LineNode(const Coord& start, const Coord& end, cFigure::Arrowhead startArrowhead, cFigure::Arrowhead endArrowhead, double lineWidth);

    void setStart(const Coord& start);
    void setEnd(const Coord& end);
};

} // namespace osg

} // namespace inet

#endif

