#include "SoundManager.hpp"
#include <iostream>
#include <random>

SoundManager::SoundManager()
    : m_musicLoaded(false),
      m_boulderLoaded(false),
      m_bowLoaded(false),
      m_laughLoaded(false),
      m_shoutLoaded(false),
      m_coinLoaded(false)
{
    m_musicLoaded = m_backgroundMusic.openFromFile("assets/sounds/background_music.ogg");
    if (m_musicLoaded) {
        m_backgroundMusic.setLoop(true);
        m_backgroundMusic.setVolume(45.f);
    } else {
        std::cerr << "[Warning] Could not load \"assets/sounds/background_music.ogg\" "
                     "- playing without background music.\n";
    }

    m_boulderLoaded = loadBuffer(m_boulderBuffer, "assets/sounds/boulder_roll.wav");
    if (m_boulderLoaded) m_boulderSound.setBuffer(m_boulderBuffer);

    m_bowLoaded = loadBuffer(m_bowBuffer, "assets/sounds/bow_shoot.wav");
    if (m_bowLoaded) m_bowSound.setBuffer(m_bowBuffer);

    m_laughLoaded = loadBuffer(m_laughBuffer, "assets/sounds/villain_laugh.wav");
    if (m_laughLoaded) m_laughSound.setBuffer(m_laughBuffer);

    m_shoutLoaded = loadBuffer(m_shoutBuffer, "assets/sounds/princess_help.wav");
    if (m_shoutLoaded) m_shoutSound.setBuffer(m_shoutBuffer);

    m_coinLoaded = loadBuffer(m_coinBuffer, "assets/sounds/coin_collect.wav");
    if (m_coinLoaded) m_coinSound.setBuffer(m_coinBuffer);
}

bool SoundManager::loadBuffer(sf::SoundBuffer& buffer, const std::string& path) {
    if (buffer.loadFromFile(path)) {
        return true;
    }
    std::cerr << "[Warning] Could not load \"" << path << "\" - that sound will be skipped.\n";
    return false;
}

void SoundManager::startBackgroundMusic() {
    if (m_musicLoaded) m_backgroundMusic.play();
}

void SoundManager::stopBackgroundMusic() {
    if (m_musicLoaded) m_backgroundMusic.stop();
}

void SoundManager::playBoulderRoll() {
    if (m_boulderLoaded) m_boulderSound.play();
}

void SoundManager::playBowShoot() {
    if (m_bowLoaded) m_bowSound.play();
}

void SoundManager::playVillainLaugh() {
    if (m_laughLoaded) m_laughSound.play();
}

void SoundManager::playPrincessShout() {
    if (m_shoutLoaded) m_shoutSound.play();
}

void SoundManager::playCoinCollect() {
    if (m_coinLoaded) m_coinSound.play();
}

float SoundManager::randomInterval(float minSeconds, float maxSeconds) {
    static std::mt19937 rng(std::random_device{}());
    std::uniform_real_distribution<float> dist(minSeconds, maxSeconds);
    return dist(rng);
}
