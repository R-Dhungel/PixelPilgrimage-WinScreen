#include "Coin.hpp"
#include "Utility.hpp"
#include <algorithm>
#include <cmath>

Coin::Coin(sf::Vector2f position)
    : m_basePosition(position),
      m_bobTimer(0.f),
      m_collected(false)
{
    m_texture = Utility::loadTextureOrPlaceholder("assets/coin.png", sf::Color(255, 210, 0));
    m_sprite.setTexture(m_texture);

    sf::Vector2u size = m_texture.getSize();
    m_sprite.setOrigin(size.x / 2.f, size.y / 2.f);

    float targetSize = 32.f;
    float scale = targetSize / static_cast<float>(std::max(size.x, size.y));
    m_sprite.setScale(scale, scale);
    m_sprite.setPosition(position);
}

void Coin::update(float dt) {
    if (m_collected) return;

    // Gentle up/down bob so coins read as collectible rather than static art.
    m_bobTimer += dt;
    float bob = std::sin(m_bobTimer * 3.f) * 4.f;
    m_sprite.setPosition(m_basePosition.x, m_basePosition.y + bob);
}

void Coin::draw(sf::RenderWindow& window) const {
    if (m_collected) return; // once picked up, it's simply gone
    GameObject::draw(window);
}
