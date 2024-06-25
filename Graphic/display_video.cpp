#include "input.hpp"


            sprite.setPosition((WIN_WIDTH - texture.getSize().x) / 2, (WIN_HEIGHT - texture.getSize().y) / 2);
            window.clear();
            window.draw(sprite);
            window.display();
            currentFrame++;
            clock.restart();
        }
    }
}
