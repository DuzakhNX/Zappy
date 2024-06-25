
#include "header.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/Network.hpp>
#include <iostream>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <cstring>
#include "tiles.hpp"

        window.clear(sf::Color::White);
        window.setView(window.getDefaultView());
        fillScreenWithSprite(&window);

        window.setView(view);

        if (map->width > 0 && map->height > 0) {
            draw_map(&window, map, textures);
        }
        window.display();
    }
    return 0;
}
