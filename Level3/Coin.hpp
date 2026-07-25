#pragma once
#include "GameObject.hpp"

// A collectible coin sitting on the slope. It doesn't move on its own
// except a small idle bob so it feels alive; Game handles the actual
// pickup check against the Prince's position.
class Coin : public GameObject {
public:
    explicit Coin(sf::Vector2f position);

    void update(float dt) override;
    void draw(sf::RenderWindow& window) const override;

    float getRadius() const { return 16.f; }
    bool isCollected() const { return m_collected; }
    void collect() { m_collected = true; }

private:
    sf::Vector2f m_basePosition;
    float m_bobTimer;
    bool m_collected;
};
