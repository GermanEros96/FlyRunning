#ifndef ENEMY_MIRA_H
#define ENEMY_MIRA_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <cstdlib>  // Para rand() y srand()
#include <ctime>    // Para time()

class Enemy_Mira {
private:
    sf::Texture miraTexture;
    sf::Sprite miraSprite;

    sf::Clock appearClock;
    sf::Clock disappearClock;
    sf::Clock waitClock;

    bool visible;
    bool shooting;
    bool waiting;
    int disappearTime;

    // ------------------------   Sonido de disparo *****************

    sf::SoundBuffer shootBuffer;
    sf::Sound shootSound;

public:
    Enemy_Mira(float windowWidth, float windowHeight);

    void update(sf::Vector2f playerPosition);
    void reset(float windowWidth, float windowHeight);
    bool hasShotPlayer(const sf::Sprite& player);
    sf::Sprite getSprite() const;
    bool isVisible() const;
};

#endif // ENEMY_MIRA_H

