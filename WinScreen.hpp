#define SFML_STATIC  // Links SFML statically so it runs seamlessly
#pragma once         // Prevents duplicate compilation errors
#include <SFML/Graphics.hpp> // Includes all SFML graphics systems

class WinScreen {
private:
    sf::Font font;               // Slot to hold the text font style
    sf::Text winText;            // Slot to hold the "WIN!" characters
    sf::RectangleShape banner;   // Slot to hold the white background box

    sf::Texture trophyTexture;   // Slots to hold raw image pixels from disk
    sf::Texture knightTexture;
    sf::Texture princessTexture;

    sf::Sprite trophySprite;     // Moveable game entities to display images
    sf::Sprite knightSprite;
    sf::Sprite princessSprite;

public:
    WinScreen();                 // Prepares, resizes, and positions elements
    void drawTo(sf::RenderWindow& window); // Renders everything onto the screen
};