//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#include "inet/environment/ground/ElevationGrid.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iterator>
#include <map>

#include "inet/common/INETMath.h"

namespace inet {

namespace physicalenvironment {

ElevationGrid::ElevationGrid(int numRows, int numColumns, deg northLatitude, deg westLongitude, deg latitudeStep, deg longitudeStep, const std::vector<float>& elevations) :
    numRows(numRows),
    numColumns(numColumns),
    northLatitude(northLatitude.get<deg>()),
    westLongitude(westLongitude.get<deg>()),
    latitudeStep(latitudeStep.get<deg>()),
    longitudeStep(longitudeStep.get<deg>()),
    elevations(elevations)
{
    if (numRows < 2 || numColumns < 2)
        throw cRuntimeError("An elevation grid needs at least 2 rows and 2 columns, but it has %d rows and %d columns", numRows, numColumns);
    if (!(this->latitudeStep > 0) || !(this->longitudeStep > 0))
        throw cRuntimeError("The steps of an elevation grid must be positive, but they are %g deg in latitude and %g deg in longitude", this->latitudeStep, this->longitudeStep);
    if (elevations.size() != (size_t)numRows * numColumns)
        throw cRuntimeError("An elevation grid of %d rows and %d columns needs %ld samples, but it got %ld", numRows, numColumns, (long)numRows * numColumns, (long)elevations.size());
}

// A point that is computed to be on the border of a grid may be off it by a rounding error.
// It still belongs to the grid: positions are accepted this far outside, in units of a cell.
static const double BORDER_TOLERANCE = 1e-9;

bool ElevationGrid::covers(deg latitude, deg longitude) const
{
    double row = (northLatitude - latitude.get<deg>()) / latitudeStep;
    double column = (longitude.get<deg>() - westLongitude) / longitudeStep;
    return -BORDER_TOLERANCE <= row && row <= numRows - 1 + BORDER_TOLERANCE && -BORDER_TOLERANCE <= column && column <= numColumns - 1 + BORDER_TOLERANCE;
}

m ElevationGrid::getElevation(deg latitude, deg longitude) const
{
    if (!covers(latitude, longitude))
        throw cRuntimeError("The elevation grid does not cover latitude %.9g deg, longitude %.9g deg", latitude.get<deg>(), longitude.get<deg>());
    m elevation = findElevation(latitude, longitude);
    if (std::isnan(elevation.get<m>()))
        throw cRuntimeError("The elevation data has a missing sample at latitude %.9g deg, longitude %.9g deg", latitude.get<deg>(), longitude.get<deg>());
    return elevation;
}

m ElevationGrid::findElevation(deg latitude, deg longitude) const
{
    if (!covers(latitude, longitude))
        return m(NaN);
    double row = std::min(std::max((northLatitude - latitude.get<deg>()) / latitudeStep, 0.0), numRows - 1.0);
    double column = std::min(std::max((longitude.get<deg>() - westLongitude) / longitudeStep, 0.0), numColumns - 1.0);
    // the last row and the last column have no neighbor beyond them: use the cell before them
    int rowIndex = std::min((int)row, numRows - 2);
    int columnIndex = std::min((int)column, numColumns - 2);
    double rowFraction = row - rowIndex;
    double columnFraction = column - columnIndex;
    const float *cell = &elevations[(size_t)rowIndex * numColumns + columnIndex];
    // a sample with zero weight is not read, so a missing sample only matters where it is needed
    double elevation = 0;
    double weights[4] = { (1 - rowFraction) * (1 - columnFraction), (1 - rowFraction) * columnFraction, rowFraction * (1 - columnFraction), rowFraction * columnFraction };
    int offsets[4] = { 0, 1, numColumns, numColumns + 1 };
    for (int i = 0; i < 4; i++)
        if (weights[i] != 0)
            elevation += weights[i] * cell[offsets[i]];
    return m(elevation);
}

static int parseTileCoordinate(const std::string& tileName, size_t pos, size_t numDigits, char positiveLetter, char negativeLetter)
{
    if (tileName.size() < pos + 1 + numDigits)
        throw cRuntimeError("Invalid SRTM HGT tile name '%s': expected a name such as N47E019", tileName.c_str());
    char letter = std::toupper(tileName[pos]);
    if (letter != positiveLetter && letter != negativeLetter)
        throw cRuntimeError("Invalid SRTM HGT tile name '%s': expected '%c' or '%c' at position %d", tileName.c_str(), positiveLetter, negativeLetter, (int)pos);
    int value = 0;
    for (size_t i = pos + 1; i < pos + 1 + numDigits; i++) {
        if (!std::isdigit(tileName[i]))
            throw cRuntimeError("Invalid SRTM HGT tile name '%s': expected a digit at position %d", tileName.c_str(), (int)i);
        value = 10 * value + (tileName[i] - '0');
    }
    return letter == positiveLetter ? value : -value;
}

ElevationGrid readSrtmHgtElevationGrid(std::istream& stream, const std::string& tileName)
{
    if (tileName.size() != 7)
        throw cRuntimeError("Invalid SRTM HGT tile name '%s': expected a name such as N47E019", tileName.c_str());
    int southLatitude = parseTileCoordinate(tileName, 0, 2, 'N', 'S');
    int westLongitude = parseTileCoordinate(tileName, 3, 3, 'E', 'W');
    std::vector<char> bytes((std::istreambuf_iterator<char>(stream)), std::istreambuf_iterator<char>());
    int size;
    if (bytes.size() == (size_t)3601 * 3601 * 2)
        size = 3601;
    else if (bytes.size() == (size_t)1201 * 1201 * 2)
        size = 1201;
    else
        throw cRuntimeError("Invalid SRTM HGT tile '%s': its data is %ld bytes, but a tile of 3601 x 3601 samples has 25934402 bytes and a tile of 1201 x 1201 samples has 2884802 bytes", tileName.c_str(), (long)bytes.size());
    std::vector<float> elevations((size_t)size * size);
    for (size_t i = 0; i < elevations.size(); i++) {
        int16_t value = (int16_t)(((uint8_t)bytes[2 * i] << 8) | (uint8_t)bytes[2 * i + 1]);
        elevations[i] = value == -32768 ? NaN : value;
    }
    double step = 1.0 / (size - 1);
    return ElevationGrid(size, size, deg(southLatitude + 1), deg(westLongitude), deg(step), deg(step), elevations);
}

static double getHeaderValue(const std::map<std::string, double>& header, const char *key)
{
    auto it = header.find(key);
    if (it == header.end())
        throw cRuntimeError("Invalid ESRI ASCII grid: the header has no '%s'", key);
    return it->second;
}

ElevationGrid readEsriAsciiElevationGrid(std::istream& stream)
{
    // the header is a sequence of "key value" pairs; the data starts at the first token that is not a key
    std::map<std::string, double> header;
    while (true) {
        stream >> std::ws;
        int c = stream.peek();
        if (c == EOF || !std::isalpha(c))
            break;
        std::string key;
        double value;
        stream >> key;
        if (!(stream >> value))
            throw cRuntimeError("Invalid ESRI ASCII grid: the header key '%s' has no numeric value", key.c_str());
        for (auto& ch : key)
            ch = std::tolower(ch);
        header[key] = value;
    }
    int numColumns = (int)getHeaderValue(header, "ncols");
    int numRows = (int)getHeaderValue(header, "nrows");
    double cellSize = getHeaderValue(header, "cellsize");
    double noDataValue = header.count("nodata_value") ? header["nodata_value"] : -9999;
    // the values belong to the cell centers
    double westLongitude = header.count("xllcenter") ? header["xllcenter"] : getHeaderValue(header, "xllcorner") + cellSize / 2;
    double southLatitude = header.count("yllcenter") ? header["yllcenter"] : getHeaderValue(header, "yllcorner") + cellSize / 2;
    if (numRows < 1 || numColumns < 1)
        throw cRuntimeError("Invalid ESRI ASCII grid: nrows = %d, ncols = %d", numRows, numColumns);
    std::vector<float> elevations((size_t)numRows * numColumns);
    for (size_t i = 0; i < elevations.size(); i++) {
        double value;
        if (!(stream >> value))
            throw cRuntimeError("Invalid ESRI ASCII grid: %d rows of %d columns need %ld values, but only %ld could be read", numRows, numColumns, (long)elevations.size(), (long)i);
        elevations[i] = value == noDataValue ? NaN : value;
    }
    stream >> std::ws;
    if (stream.peek() != EOF)
        throw cRuntimeError("Invalid ESRI ASCII grid: there is more data after the %ld values of %d rows of %d columns", (long)elevations.size(), numRows, numColumns);
    return ElevationGrid(numRows, numColumns, deg(southLatitude + (numRows - 1) * cellSize), deg(westLongitude), deg(cellSize), deg(cellSize), elevations);
}

} // namespace physicalenvironment

} // namespace inet

