#define SFML_STATIC
#include <SFML/Graphics.hpp>
#include "WinScreen.hpp"

int main() {
    // Opens a pristine 800x600 resolution window
    sf::RenderWindow window(sf::VideoMode(800, 600), "Pixel Pilgrimage - Victory Screen");
    window.setFramerateLimit(60); // Keeps everything locked to a smooth 60fps frame rate

    WinScreen victoryScreen; // Triggers the setup code to prep images and fonts

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close(); // Safely closes game window
        }

        window.clear(sf::Color(235, 235, 235)); // Fills background with clean light gray
        
        victoryScreen.drawTo(window); // Renders the custom win screen content array
        
        window.display(); // Flips display buffer onto laptop hardware monitor screen
    }
    return 0;
}