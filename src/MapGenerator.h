#pragma once

#include "MapData.h"
#include "Random.h"

#include <vector>

class MapGenerator
{
public:
    explicit MapGenerator(const MapConfig& config);

    MapData generate();

private:
    struct Point
    {
        int col, row;
    };

    MapConfig m_config;
    Random    m_rng;

    void createGrid(MapData& map);

    std::vector<int> zigzagPath(
        int fromCol, int fromRow, int toCol, int toRow,
        int gridWidth, const MapData& map,
        int prependIdx, int appendIdx);

    std::vector<std::vector<int>> generatePaths(const MapData& map);

    void setUpConnections(const std::vector<std::vector<int>>& paths, MapData& map);
    void removeCrossConnections(MapData& map);
    void pruneUnusedNodes(MapData& map);
    void assignNodeTypes(MapData& map);
    void validateAndPrune(MapData& map);
};
