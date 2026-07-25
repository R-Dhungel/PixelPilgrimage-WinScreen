#pragma once
#include "GameObject.hpp"
#include "SoundManager.hpp"

// The captured princess. She doesn't act on her own physically - she's
// positioned relative to the villain each frame (carried during the
// intro, then waiting beside him at the top once the fight begins).
// She does periodically cry out for help, which is driven by
// updateVoiceTimer() below.
class Princess : public GameObject {
public:
    Princess();

    void update(float dt) override; // currently just a hook, kept for consistency

    void followAnchor(sf::Vector2f anchorPosition);

    // Call once per frame (intro and playing states) so she occasionally
    // shouts for help at a random, non-repetitive interval.
    void updateVoiceTimer(float dt, SoundManager& soundManager);

    void resetVoiceTimer();

private:
    sf::Vector2f m_offset; // her position relative to whatever she's anchored to

    float m_shoutTimer;
    float m_shoutInterval;
};
