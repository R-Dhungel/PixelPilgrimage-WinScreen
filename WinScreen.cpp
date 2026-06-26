#include "WinScreen.hpp"

WinScreen::WinScreen() {
    // 1. Load your font file using its exact name from your folder
    font.loadFromFile("snap.ttf.TTF");

    // 2. Set up the text properties
    winText.setFont(font);
    winText.setString("WIN!");
    winText.setCharacterSize(55);
    winText.setFillColor(sf::Color::Black);
    winText.setStyle(sf::Text::Bold);

    // 3. Set up the white box container
    banner.setSize(sf::Vector2f(300.f, 90.f));
    banner.setFillColor(sf::Color::White);
    banner.setOutlineColor(sf::Color::Black);
    banner.setOutlineThickness(4.f);
    banner.setPosition(250.f, 50.f); 

    // 4. Center Formula to put the "WIN!" exactly in the middle of the box
    sf::FloatRect textRect = winText.getLocalBounds();
    winText.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);
    winText.setPosition(banner.getPosition().x + (banner.getSize().x / 2.0f), banner.getPosition().y + (banner.getSize().y / 2.0f));

    // 5. Load your images using their single extension names (.png)
    trophyTexture.loadFromFile("trophy.png");
    knightTexture.loadFromFile("knight.png");
    princessTexture.loadFromFile("princess.png");

    // 6. Big sizes from before, just moved higher up so they don't go off-screen!
    trophySprite.setTexture(trophyTexture);
    trophySprite.setScale(0.40f, 0.40f);      // Restores your favorite big size
    trophySprite.setPosition(10.f, 150.f);     // Moved left and up so it doesn't clip

    knightSprite.setTexture(knightTexture);
    knightSprite.setScale(0.45f, 0.45f);      // Restores your favorite big size
    knightSprite.setPosition(260.f, 150.f);    // Shifted to sit perfectly in the middle

    princessSprite.setTexture(princessTexture);
    princessSprite.setScale(0.50f, 0.50f);    // Restores your favorite big size
    princessSprite.setPosition(500.f, 140.f);    // Shifted left so she stays on screen
}

void WinScreen::drawTo(sf::RenderWindow& window) {
    // Draws elements layer by layer onto your window
    window.draw(banner);
    window.draw(winText);
    window.draw(trophySprite);
    window.draw(knightSprite);
    window.draw(princessSprite);
}