#include "MapGenerator.h"
#include "MapRenderer.h"

#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>

int main()
{
    sf::RenderWindow window(
        sf::VideoMode(unsigned(MapRenderer::WINDOW_W), unsigned(MapRenderer::WINDOW_H)),
        "Map Generator", sf::Style::Close);
    window.setFramerateLimit(60);

    sf::Font font;
    if (!font.loadFromFile("resources/arial.ttf"))
    {
        std::cerr << "Fatal: could not load resources/arial.ttf\n";
        return 1;
    }
    MapRenderer renderer(font);

    MapConfig config;
    MapGenerator generator(config);
    MapData map = generator.generate();

    auto updateTitle = [&]()
    {
        window.setTitle("Map Generator  |  seed: " + std::to_string(map.usedSeed)
                        + "  |  Space=regen  S=seed");
    };
    updateTitle();

    while (window.isOpen())
    {
        sf::Event ev{};
        while (window.pollEvent(ev))
        {
            if (ev.type == sf::Event::Closed)
            {
                window.close();
            }
            if (ev.type == sf::Event::KeyPressed)
            {
                if (ev.key.code == sf::Keyboard::Space)
                {
                    config.seed = -1;
                    map = MapGenerator(config).generate();
                    updateTitle();
                }
                else if (ev.key.code == sf::Keyboard::S)
                {
                    std::cout << "Seed (-1=random): ";
                    std::string line;
                    std::getline(std::cin, line);
                    try
                    {
                        config.seed = std::stoi(line);
                    }
                    catch (...)
                    {
                        config.seed = -1;
                    }
                    map = MapGenerator(config).generate();
                    updateTitle();
                }
            }
        }

        window.clear(sf::Color(30, 30, 40));
        renderer.draw(window, map);
        window.display();
    }

    return 0;
}
