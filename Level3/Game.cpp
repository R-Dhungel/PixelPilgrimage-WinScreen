#include "Game.hpp"
#include "Constants.hpp"
#include <sstream>
#include <algorithm>
#include <cmath>

Game::Game()
    : m_window(sf::VideoMode(Constants::WINDOW_WIDTH, Constants::WINDOW_HEIGHT), "Rescue the Princess"),
      m_prince(Constants::SLOPE_START, Constants::SLOPE_END),
      m_villain(Constants::SLOPE_START, Constants::SLOPE_END),
      m_princess(),
      m_coinsCollected(0),
      m_state(GameState::Intro),
      m_introSpeed(0.35f)
{
    m_window.setFramerateLimit(60);

    if (m_backgroundTexture.loadFromFile("assets/background.png")) {
        m_backgroundSprite.setTexture(m_backgroundTexture);
        sf::Vector2u texSize = m_backgroundTexture.getSize();
        m_backgroundSprite.setScale(
            static_cast<float>(Constants::WINDOW_WIDTH) / texSize.x,
            static_cast<float>(Constants::WINDOW_HEIGHT) / texSize.y
        );
    }

    m_fontLoaded =
        m_font.loadFromFile("assets/font.ttf") ||
        m_font.loadFromFile("C:/Windows/Fonts/arial.ttf") ||
        m_font.loadFromFile("C:/Windows/Fonts/segoeui.ttf");

    if (m_fontLoaded) {
        m_hudText.setFont(m_font);
        m_hudText.setCharacterSize(22);
        m_hudText.setFillColor(sf::Color::White);
        m_hudText.setOutlineColor(sf::Color::Black);
        m_hudText.setOutlineThickness(1.f);
        m_hudText.setPosition(20.f, 20.f);

        m_messageText.setFont(m_font);
        m_messageText.setCharacterSize(36);
        m_messageText.setFillColor(sf::Color::White);
        m_messageText.setOutlineColor(sf::Color::Black);
        m_messageText.setOutlineThickness(2.f);
    }

    m_princess.followAnchor(m_villain.getPosition());
    spawnCoins();

    // Loops for the whole session; individual sound effects (boulder,
    // bow, laugh, shout, coin) layer on top of this.
    m_soundManager.startBackgroundMusic();
}

void Game::spawnCoins() {
    m_coins.clear();
    m_coinsCollected = 0;

    sf::Vector2f diff = Constants::SLOPE_END - Constants::SLOPE_START;
    float length = std::sqrt(diff.x * diff.x + diff.y * diff.y);
    sf::Vector2f dir = diff / length;
    sf::Vector2f perpendicular(-dir.y, dir.x); // 90 degrees off the slope

    for (int i = 0; i < Constants::NUM_COINS; ++i) {
        // Spread coins between just past the start and just before the
        // villain's spot at the top, alternating above/below the path.
        float t = 0.12f + (0.8f * i) / static_cast<float>(std::max(1, Constants::NUM_COINS - 1));
        sf::Vector2f basePos = Constants::SLOPE_START + diff * t;
        float side = (i % 2 == 0) ? 1.f : -1.f;
        sf::Vector2f offsetPos = basePos + perpendicular * (35.f * side);
        m_coins.emplace_back(offsetPos);
    }
}

void Game::run() {
    sf::Clock clock;
    while (m_window.isOpen()) {
        float dt = clock.restart().asSeconds();
        processEvents();
        update(dt);
        render();
    }
}

void Game::processEvents() {
    sf::Event event;
    while (m_window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            m_window.close();
        }
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Space && m_state == GameState::Playing) {
                m_prince.jump();
            }
            if (event.key.code == sf::Keyboard::R &&
                (m_state == GameState::GameOver || m_state == GameState::Won)) {
                restart();
            }
            if (event.key.code == sf::Keyboard::Escape) {
                m_window.close();
            }
        }
    }
}

void Game::update(float dt) {
    // The villain laughs and the princess calls for help throughout both
    // the intro and the fight - not just while the prince is climbing.
    m_villain.updateLaughTimer(dt, m_soundManager);
    m_princess.updateVoiceTimer(dt, m_soundManager);

    if (m_state == GameState::Intro) {
        m_villain.advanceTowardTop(dt, m_introSpeed);
        m_princess.followAnchor(m_villain.getPosition());

        if (m_villain.hasReachedTop()) {
            m_villain.snapToTop();
            m_princess.followAnchor(m_villain.getPosition());
            m_state = GameState::Playing;
        }
        return;
    }

    if (m_state != GameState::Playing) {
        return;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::W)) {
        m_prince.moveUp(dt);
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::S)) {
        m_prince.moveDown(dt);
    }

    m_prince.update(dt);
    m_villain.attack(dt, m_prince.getPosition(), m_projectiles, m_soundManager);

    for (auto& projectile : m_projectiles) {
        projectile->update(dt);
    }

    for (auto& coin : m_coins) {
        coin.update(dt);
    }

    checkCollisions();

    m_projectiles.erase(
        std::remove_if(m_projectiles.begin(), m_projectiles.end(),
            [this](const std::unique_ptr<Projectile>& p) {
                return p->isDead() || p->isOffScreen(m_window.getSize().x, m_window.getSize().y);
            }),
        m_projectiles.end()
    );

    if (!m_prince.isAlive()) {
        m_state = GameState::GameOver;
    } else if (m_prince.getProgress() >= 1.f) {
        m_state = GameState::Won;
    }
}

void Game::checkCollisions() {
    sf::Vector2f princePos = m_prince.getPosition();
    float princeRadius = m_prince.getRadius();

    for (auto& projectile : m_projectiles) {
        if (projectile->isDead()) continue;

        // Jumping only dodges rolling stones, not arrows.
        if (m_prince.isJumping() && projectile->isStone()) continue;

        sf::Vector2f diff = princePos - projectile->getPosition();
        float distance = std::sqrt(diff.x * diff.x + diff.y * diff.y);

        if (distance < princeRadius + projectile->getRadius()) {
            if (!m_prince.isInvulnerable()) {
                m_prince.takeDamage(1); // one life per hit
            }
            projectile->kill();
        }
    }

    for (auto& coin : m_coins) {
        if (coin.isCollected()) continue;

        sf::Vector2f diff = princePos - coin.getPosition();
        float distance = std::sqrt(diff.x * diff.x + diff.y * diff.y);

        if (distance < princeRadius + coin.getRadius()) {
            coin.collect();
            ++m_coinsCollected;
            m_soundManager.playCoinCollect();
        }
    }
}

void Game::render() {
    m_window.clear(sf::Color::Black);
    m_window.draw(m_backgroundSprite);

    m_villain.draw(m_window);
    m_princess.draw(m_window);

    for (auto& coin : m_coins) {
        coin.draw(m_window);
    }
    for (auto& projectile : m_projectiles) {
        projectile->draw(m_window);
    }
    m_prince.draw(m_window);

    if (m_fontLoaded) {
        if (m_state == GameState::Playing || m_state == GameState::Intro) {
            // Progress percentage is intentionally not shown - coins are
            // the on-screen sense of how far along the run is.
            std::ostringstream hud;
            hud << "Lives: " << m_prince.getLives()
                << "   Coins: " << m_coinsCollected << "/" << Constants::NUM_COINS;
            m_hudText.setString(hud.str());
            m_window.draw(m_hudText);
        }

        if (m_state == GameState::Intro) {
            m_messageText.setString("The villain has taken the princess! Catch him!");
        } else if (m_state == GameState::GameOver) {
            m_messageText.setString("GAME OVER - Press R to try again");
        } else if (m_state == GameState::Won) {
            m_messageText.setString("You rescued the princess! Press R to play again");
        }

        if (m_state != GameState::Playing) {
            sf::FloatRect bounds = m_messageText.getLocalBounds();
            m_messageText.setPosition(
                Constants::WINDOW_WIDTH / 2.f - bounds.width / 2.f, 40.f);
            m_window.draw(m_messageText);
        }
    }

    m_window.display();
}

void Game::restart() {
    m_prince.reset();
    m_villain.reset();
    m_princess.followAnchor(m_villain.getPosition());
    m_princess.resetVoiceTimer();
    m_projectiles.clear();
    spawnCoins();
    m_state = GameState::Intro;
}
