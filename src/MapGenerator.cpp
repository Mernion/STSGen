#include "MapGenerator.h"

#include <cmath>
#include <iostream>

MapGenerator::MapGenerator(const MapConfig& config)
    : m_config(config)
    , m_rng(0)
{
    if (m_config.seed < 0)
    {
        std::random_device rd;
        m_config.seed = static_cast<int>(rd());
    }
    m_rng = Random(m_config.seed);
}

void MapGenerator::createGrid(MapData& map)
{
    int N = map.columns * map.rows;
    map.nodes.resize(N);

    int mid = map.rows / 2;

    for (int col = 0; col < map.columns; ++col)
    {
        bool edge = (col == 0 || col == map.columns - 1);
        for (int row = 0; row < map.rows; ++row)
        {
            auto& node  = map.at(col, row);
            node.column = static_cast<int16_t>(col);
            node.row    = static_cast<int16_t>(row);
            node.alive  = edge ? (row == mid) : true;
        }
    }
}

std::vector<int> MapGenerator::zigzagPath(
    int fromCol, int fromRow, int toCol, int toRow,
    int gridWidth, const MapData& map,
    int prependIdx, int appendIdx)
{
    std::vector<int> path;
    path.reserve(toCol - fromCol + 3);
    path.push_back(prependIdx);
    path.push_back(map.index(fromCol, fromRow));

    int lastRow = fromRow;
    for (int col = fromCol + 1; col < toCol; ++col)
    {
        int remaining = toCol - col;
        int candidates[3];
        int count = 0;

        if (std::abs(toRow - lastRow) <= remaining)
        {
            candidates[count++] = lastRow;
        }
        if (lastRow - 1 >= 0 && std::abs(toRow - (lastRow - 1)) <= remaining)
        {
            candidates[count++] = lastRow - 1;
        }
        if (lastRow + 1 < gridWidth && std::abs(toRow - (lastRow + 1)) <= remaining)
        {
            candidates[count++] = lastRow + 1;
        }
        if (count == 0)
        {
            candidates[count++] = lastRow;
        }

        lastRow = candidates[m_rng.randInt(0, count - 1)];
        path.push_back(map.index(col, lastRow));
    }

    path.push_back(map.index(toCol, toRow));
    path.push_back(appendIdx);
    return path;
}

std::vector<std::vector<int>> MapGenerator::generatePaths(const MapData& map)
{
    int colCount  = map.columns;
    int gridWidth = map.rows;
    int mid       = gridWidth / 2;
    int lastCol   = colCount - 1;
    int preBoss   = lastCol - 1;
    int nStart    = std::min(m_config.numOfStartingNodes, gridWidth);
    int nPreBoss  = std::min(m_config.numOfPreBossNodes,  gridWidth);

    std::vector<int> rows(gridWidth);
    for (int i = 0; i < gridWidth; ++i)
    {
        rows[i] = i;
    }

    m_rng.shuffle(rows);
    std::vector<Point> starts(nStart);
    for (int i = 0; i < nStart; ++i)
    {
        starts[i] = {1, rows[i]};
    }

    m_rng.shuffle(rows);
    std::vector<Point> ends(nPreBoss);
    for (int i = 0; i < nPreBoss; ++i)
    {
        ends[i] = {preBoss, rows[i]};
    }

    int startIdx = map.index(0, mid);
    int bossIdx  = map.index(lastCol, mid);

    auto makePath = [&](Point from, Point to)
    {
        return zigzagPath(from.col, from.row, to.col, to.row,
                          gridWidth, map, startIdx, bossIdx);
    };

    int base = std::max(nStart, nPreBoss);
    std::vector<std::vector<int>> paths;
    paths.reserve(base + m_config.extraPaths);

    for (int i = 0; i < base; ++i)
    {
        paths.push_back(makePath(starts[i % nStart], ends[i % nPreBoss]));
    }

    int extra = 0;
    for (int i = 0; i < nStart && extra < m_config.extraPaths; ++i)
    {
        for (int j = 0; j < nPreBoss && extra < m_config.extraPaths; ++j)
        {
            if (i == j && i < base)
            {
                continue;
            }
            paths.push_back(makePath(starts[i], ends[j]));
            ++extra;
        }
    }

    while (extra < m_config.extraPaths)
    {
        paths.push_back(makePath(
            starts[m_rng.randInt(0, nStart - 1)],
            ends[m_rng.randInt(0, nPreBoss - 1)]));
        ++extra;
    }

    return paths;
}

void MapGenerator::setUpConnections(
    const std::vector<std::vector<int>>& paths, MapData& map)
{
    for (auto& path : paths)
    {
        for (size_t i = 0; i + 1 < path.size(); ++i)
        {
            map.nodes[path[i]].Connect(path[i + 1]);
            map.nodes[path[i + 1]].ConnectIn(path[i]);
        }
    }
}

void MapGenerator::removeCrossConnections(MapData& map)
{
    for (int row = 0; row < map.rows - 1; ++row)
    {
        for (int col = 0; col < map.columns - 1; ++col)
        {
            auto& bl = map.at(col,     row);
            auto& br = map.at(col,     row + 1);
            int trIdx = map.index(col + 1, row + 1);
            int tlIdx = map.index(col + 1, row);

            if (!bl.alive || !br.alive ||
                !map.nodes[tlIdx].alive || !map.nodes[trIdx].alive)
            {
                continue;
            }
            if (bl.connectionCount == 0 && br.connectionCount == 0)
            {
                continue;
            }

            bool cross = bl.isConnected(trIdx) && br.isConnected(tlIdx);
            if (!cross)
            {
                continue;
            }

            bl.Connect(tlIdx);
            map.nodes[tlIdx].ConnectIn(map.index(col, row));
            br.Connect(trIdx);
            map.nodes[trIdx].ConnectIn(map.index(col, row + 1));

            float roll = m_rng.randFloat();
            if (roll < 0.2f)
            {
                bl.Disconnect(trIdx);
                map.nodes[trIdx].DisconnectIn(map.index(col, row));
                br.Disconnect(tlIdx);
                map.nodes[tlIdx].DisconnectIn(map.index(col, row + 1));
            }
            else if (roll < 0.6f)
            {
                bl.Disconnect(trIdx);
                map.nodes[trIdx].DisconnectIn(map.index(col, row));
            }
            else
            {
                br.Disconnect(tlIdx);
                map.nodes[tlIdx].DisconnectIn(map.index(col, row + 1));
            }
        }
    }
}

void MapGenerator::pruneUnusedNodes(MapData& map)
{
    int N = static_cast<int>(map.nodes.size());
    std::vector<uint8_t> used(N, 0);

    for (int i = 0; i < N; ++i)
    {
        auto& node = map.nodes[i];
        if (!node.alive)
        {
            continue;
        }
        if (node.connectionCount > 0)
        {
            used[i] = 1;
            for (uint8_t c = 0; c < node.connectionCount; ++c)
            {
                used[node.connections[c]] = 1;
            }
        }
    }

    int removed = 0;
    for (int i = 0; i < N; ++i)
    {
        if (map.nodes[i].alive && !used[i])
        {
            map.nodes[i].alive = false;
            ++removed;
        }
    }

    if (removed > 0)
    {
        std::cout << "[MapGenerator] Pruned " << removed << " unconnected node(s).\n";
    }
}

void MapGenerator::assignNodeTypes(MapData& map)
{
    int lastCol = map.columns - 1;

    for (auto& node : map.nodes)
    {
        if (!node.alive)
        {
            continue;
        }
        if (node.column == 0)
        {
            node.type = Start;
        }
        else if (node.column == lastCol)
        {
            node.type = Boss;
        }
        else
        {
            node.type = (m_rng.randInt(0, 3) == 0) ? Merchant : Enemy;
        }
    }
}

void MapGenerator::validateAndPrune(MapData& map)
{
    int N = static_cast<int>(map.nodes.size());
    int mid = map.rows / 2;
    int startIdx = map.index(0, mid);
    int bossIdx  = map.index(map.columns - 1, mid);

    std::vector<uint8_t> fwdVisited(N, 0);
    {
        std::vector<int> q;
        q.reserve(N);
        q.push_back(startIdx);
        fwdVisited[startIdx] = 1;
        for (int head = 0; head < static_cast<int>(q.size()); ++head)
        {
            auto& node = map.nodes[q[head]];
            for (uint8_t c = 0; c < node.connectionCount; ++c)
            {
                int nb = node.connections[c];
                if (!fwdVisited[nb])
                {
                    fwdVisited[nb] = 1;
                    q.push_back(nb);
                }
            }
        }
    }

    std::vector<uint8_t> revVisited(N, 0);
    {
        std::vector<int> q;
        q.reserve(N);
        q.push_back(bossIdx);
        revVisited[bossIdx] = 1;
        for (int head = 0; head < static_cast<int>(q.size()); ++head)
        {
            auto& node = map.nodes[q[head]];
            for (uint8_t c = 0; c < node.inConnectionCount; ++c)
            {
                int nb = node.inConnections[c];
                if (!revVisited[nb])
                {
                    revVisited[nb] = 1;
                    q.push_back(nb);
                }
            }
        }
    }

    int removed = 0;
    for (int i = 0; i < N; ++i)
    {
        if (!map.nodes[i].alive)
        {
            continue;
        }
        if (!fwdVisited[i] || !revVisited[i])
        {
            map.nodes[i].alive = false;
            ++removed;
        }
    }

    if (removed > 0)
    {
        for (auto& node : map.nodes)
        {
            if (!node.alive)
            {
                continue;
            }
            for (uint8_t c = node.connectionCount; c-- > 0;)
            {
                if (!map.nodes[node.connections[c]].alive)
                {
                    node.Disconnect(node.connections[c]);
                }
            }
            for (uint8_t c = node.inConnectionCount; c-- > 0;)
            {
                if (!map.nodes[node.inConnections[c]].alive)
                {
                    node.DisconnectIn(node.inConnections[c]);
                }
            }
        }
        std::cout << "[MapGenerator] BFS pruned " << removed << " unreachable node(s).\n";
    }
}

MapData MapGenerator::generate()
{
    int gridWidth   = std::max(m_config.gridWidth,
                        std::max(m_config.numOfStartingNodes, m_config.numOfPreBossNodes));
    int columnCount = std::max(3, m_config.columnCount);

    MapData map;
    map.usedSeed = m_config.seed;
    map.columns  = columnCount;
    map.rows     = gridWidth;

    createGrid(map);

    auto paths = generatePaths(map);
    setUpConnections(paths, map);
    removeCrossConnections(map);
    pruneUnusedNodes(map);
    assignNodeTypes(map);
    validateAndPrune(map);

    int alive = 0;
    for (auto& n : map.nodes)
    {
        if (n.alive)
        {
            ++alive;
        }
    }
    std::cout << "[MapGenerator] seed=" << m_config.seed
              << "  nodes=" << alive << "/" << map.nodes.size() << "\n";

    return map;
}
