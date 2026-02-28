#pragma once

#include "MapData.h"

#include <SFML/Graphics.hpp>

class MapRenderer
{
public:
    static constexpr float WINDOW_W    = 1280.f;
    static constexpr float WINDOW_H    = 640.f;
    static constexpr float NODE_RADIUS = 14.f;
    static constexpr float PAD_X       = 60.f;
    static constexpr float PAD_Y       = 80.f;

    explicit MapRenderer(const sf::Font& font);

    void draw(sf::RenderWindow& window, const MapData& map) const;

private:
    sf::Font m_font;

    sf::Vector2f nodePosition(const MapNode& node, int columnCount, int gridWidth) const;
    sf::Color    colorForType(NodeType t) const;
};
