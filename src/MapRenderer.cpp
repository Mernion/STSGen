#include "MapRenderer.h"

MapRenderer::MapRenderer(const sf::Font& font)
    : m_font(font)
{
}

sf::Vector2f MapRenderer::nodePosition(const MapNode& node,
                                       int columnCount, int gridWidth) const
{
    float u = (columnCount <= 1) ? 0.5f : float(node.column) / (columnCount - 1);
    float v = (gridWidth   <= 1) ? 0.5f : float(node.row)    / (gridWidth - 1);

    bool edge = (node.column == 0 || node.column == columnCount - 1);
    if (edge)
    {
        v = 0.5f;
    }

    return { PAD_X + u * (WINDOW_W - 2 * PAD_X),
             PAD_Y + v * (WINDOW_H - 2 * PAD_Y) };
}

sf::Color MapRenderer::colorForType(NodeType t) const
{
    switch (t)
    {
        case Start:    return sf::Color(50, 200, 50);
        case Boss:     return sf::Color(220, 40, 40);
        case Enemy:    return sf::Color(160, 160, 160);
        case Merchant: return sf::Color(240, 220, 40);
    }
    return sf::Color::White;
}

void MapRenderer::draw(sf::RenderWindow& window, const MapData& map) const
{
    for (auto& node : map.nodes)
    {
        if (!node.alive)
        {
            continue;
        }
        auto pos = nodePosition(node, map.columns, map.rows);
        for (uint8_t c = 0; c < node.connectionCount; ++c)
        {
            auto& target = map.nodes[node.connections[c]];
            if (!target.alive)
            {
                continue;
            }
            auto tpos = nodePosition(target, map.columns, map.rows);
            sf::Vertex line[] = {
                { pos,  sf::Color(100, 100, 100) },
                { tpos, sf::Color(100, 100, 100) }
            };
            window.draw(line, 2, sf::Lines);
        }
    }

    for (auto& node : map.nodes)
    {
        if (!node.alive)
        {
            continue;
        }
        auto pos = nodePosition(node, map.columns, map.rows);

        sf::CircleShape circle(NODE_RADIUS);
        circle.setFillColor(colorForType(node.type));
        circle.setOutlineColor(sf::Color::White);
        circle.setOutlineThickness(1.5f);
        circle.setOrigin(NODE_RADIUS, NODE_RADIUS);
        circle.setPosition(pos);
        window.draw(circle);

        sf::Text label(nodeTypeName(node.type), m_font, 10);
        label.setFillColor(sf::Color::White);
        auto b = label.getLocalBounds();
        label.setOrigin(b.width / 2.f, b.height + 4.f);
        label.setPosition(pos.x, pos.y - NODE_RADIUS - 2.f);
        window.draw(label);
    }
}
