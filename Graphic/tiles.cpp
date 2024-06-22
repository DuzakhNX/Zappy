#include "tiles.hpp"

Tile::Tile(sf::Texture& texture, float x, float y)
        : sprite(texture), position(x, y) {
        sprite.setPosition(position);
}

void Tile::setResources(const Resources& res, const std::unordered_map<std::string, sf::Texture>& textures) {
    resources = res;
    resourceSprites.clear();

    // Collect all resources to be displayed
    if (res.food > 0) resourceSprites.emplace_back(textures.at("food"));
    if (res.linemate > 0) resourceSprites.emplace_back(textures.at("linemate"));
    if (res.deraumere > 0) resourceSprites.emplace_back(textures.at("deraumere"));
    if (res.sibur > 0) resourceSprites.emplace_back(textures.at("sibur"));
    if (res.mendiane > 0) resourceSprites.emplace_back(textures.at("mendiane"));
    if (res.phiras > 0) resourceSprites.emplace_back(textures.at("phiras"));
    if (res.thystame > 0) resourceSprites.emplace_back(textures.at("thystame"));

    // Calculate positions for resource sprites
    const int maxResourcesPerRow = 7;
    const float spacing = 30.0f;
    const float resourceSize = 10.0f;
    const float additionalOffsetX = 250.0f; // Add this line for additional rightward offset

    for (size_t i = 0; i < resourceSprites.size(); ++i) {
        float offsetX = (i % maxResourcesPerRow) * (resourceSize + spacing) + additionalOffsetX; // Adjusted line
        float offsetY = (i / maxResourcesPerRow) * (resourceSize + spacing) + 100.0f;

        resourceSprites[i].setScale(0.5f, 0.5f); // Scale down the resource sprites
        resourceSprites[i].setPosition(position.x + offsetX, position.y + offsetY);
    }
}

void Tile::draw(sf::RenderWindow& window) {
    window.draw(sprite);
        for (auto& resourceSprite : resourceSprites) {
            window.draw(resourceSprite);
        }
}

bool Tile::isMouseOver(const sf::Vector2f& mousePos) const {
    return sprite.getGlobalBounds().contains(mousePos);
}

bool Tile::isClicked(const sf::Vector2f& mousePos, sf::Event event) const {
    return isMouseOver(mousePos) && event.type == sf::Event::MouseButtonPressed &&
    event.mouseButton.button == sf::Mouse::Left;
}

const Resources& Tile::getResources() const {
    return resources;
}

Board::Board() {
    if (!font.loadFromFile("font/arial.ttf")) {
        std::cerr << "Failed to load font" << std::endl;
    }
    text.setFont(font);
    text.setCharacterSize(14);
    text.setFillColor(sf::Color::Black);
}

void Board::setResources(const Resources& res) {
    resources = res;
    std::stringstream ss;
    ss << "Food: " << resources.food << "\n"
       << "Linemate: " << resources.linemate << "\n"
       << "Deraumere: " << resources.deraumere << "\n"
       << "Sibur: " << resources.sibur << "\n"
       << "Mendiane: " << resources.mendiane << "\n"
       << "Phiras: " << resources.phiras << "\n"
       << "Thystame: " << resources.thystame << "\n";
    text.setString(ss.str());
}

void Board::draw(sf::RenderWindow& window) {
    sf::RectangleShape background(sf::Vector2f(200, 150));
    background.setFillColor(sf::Color(200, 200, 200, 150));
    background.setPosition(10, 10);

    text.setPosition(20, 20);

    window.draw(background);
    window.draw(text);
}

