#pragma once

#include <cstdint>
#include <vector>

enum NodeType : uint8_t
{
    Start,
    Boss,
    Enemy,
    Merchant
};

inline const char* nodeTypeName(NodeType t)
{
    switch (t)
    {
        case Start:    return "Start";
        case Boss:     return "Boss";
        case Enemy:    return "Enemy";
        case Merchant: return "Merchant";
    }
    return "?";
}

static constexpr int MAX_CONNECTIONS = 4;

struct MapNode
{
    int      connections[MAX_CONNECTIONS]   = {};
    int      inConnections[MAX_CONNECTIONS] = {};
    int16_t  column            = 0;
    int16_t  row               = 0;
    uint8_t  connectionCount   = 0;
    uint8_t  inConnectionCount = 0;
    NodeType type              = Enemy;
    bool     alive             = false;

    bool isConnected(int idx) const
    {
        for (uint8_t i = 0; i < connectionCount; ++i)
        {
            if (connections[i] == idx)
            {
                return true;
            }
        }
        return false;
    }

    void Connect(int idx)
    {
        if (connectionCount >= MAX_CONNECTIONS || isConnected(idx))
        {
            return;
        }
        connections[connectionCount++] = idx;
    }

    void Disconnect(int idx)
    {
        for (uint8_t i = 0; i < connectionCount; ++i)
        {
            if (connections[i] == idx)
            {
                connections[i] = connections[--connectionCount];
                return;
            }
        }
    }

    void ConnectIn(int idx)
    {
        if (inConnectionCount >= MAX_CONNECTIONS)
        {
            return;
        }
        for (uint8_t i = 0; i < inConnectionCount; ++i)
        {
            if (inConnections[i] == idx)
            {
                return;
            }
        }
        inConnections[inConnectionCount++] = idx;
    }

    void DisconnectIn(int idx)
    {
        for (uint8_t i = 0; i < inConnectionCount; ++i)
        {
            if (inConnections[i] == idx)
            {
                inConnections[i] = inConnections[--inConnectionCount];
                return;
            }
        }
    }
};

struct MapConfig
{
    int   columnCount        = 8;
    int   gridWidth          = 4;
    int   numOfStartingNodes = 3;
    int   numOfPreBossNodes  = 3;
    int   extraPaths         = 2;
    int   seed               = -1;  // -1 = random
};

struct MapData
{
    int usedSeed = 0;
    int columns  = 0;  
    int rows     = 0;  
    std::vector<MapNode> nodes;  

    int index(int col, int row) const
    {
        return col * rows + row;
    }

    MapNode& at(int col, int row)
    {
        return nodes[index(col, row)];
    }

    const MapNode& at(int col, int row) const
    {
        return nodes[index(col, row)];
    }
};
