#pragma once
#include <SFML/Audio.hpp>
#include <string>

// Central place for every sound effect and the background music track.
// Loading is "best effort" - exactly like Utility::loadTextureOrPlaceholder
// does for images: if a sound file isn't there yet, we just print a
// warning and silently skip playing it instead of crashing. That way you
// can drop in each .wav/.ogg whenever it's ready and nothing else needs
// to change.
class SoundManager {
public:
    SoundManager();

    void startBackgroundMusic();
    void stopBackgroundMusic();

    void playBoulderRoll();
    void playBowShoot();
    void playVillainLaugh();
    void playPrincessShout();
    void playCoinCollect();

    // Used by Villain/Princess to pick a random wait before their next
    // laugh/shout, so it doesn't sound like a metronome.
    static float randomInterval(float minSeconds, float maxSeconds);

private:
    bool loadBuffer(sf::SoundBuffer& buffer, const std::string& path);

    sf::Music m_backgroundMusic;
    bool m_musicLoaded;

    sf::SoundBuffer m_boulderBuffer;
    sf::SoundBuffer m_bowBuffer;
    sf::SoundBuffer m_laughBuffer;
    sf::SoundBuffer m_shoutBuffer;
    sf::SoundBuffer m_coinBuffer;

    sf::Sound m_boulderSound;
    sf::Sound m_bowSound;
    sf::Sound m_laughSound;
    sf::Sound m_shoutSound;
    sf::Sound m_coinSound;

    bool m_boulderLoaded;
    bool m_bowLoaded;
    bool m_laughLoaded;
    bool m_shoutLoaded;
    bool m_coinLoaded;
};
