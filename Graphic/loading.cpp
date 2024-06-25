#include "input.hpp"


        window.clear(sf::Color::White);
        window.draw(loadingText);
        window.display();
        static sf::Clock loadingClock;
        if (loadingClock.getElapsedTime().asSeconds() > 2.0f) {
             loading = false;
        }
    }
   // draw_map(window, mapData);
}
