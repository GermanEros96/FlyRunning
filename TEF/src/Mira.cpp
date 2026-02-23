#include "Mira.h"

#ifndef ENEMY_MIRA_H
#define ENEMY_MIRA_H

#include <SFML/Graphics.hpp>
#include "Enemy.h"

class Enemy_Mira {
private:
    sf::Sprite sprite;
    sf::Texture texture;
    sf::Vector2f position;
    sf::Clock followClock;
    sf::Clock shootClock;
    bool isFollowing;
    bool hasShot;

public:
    Enemy_Mira(float startX, float startY) {
        if (!texture.loadFromFile("mira.png")) {
            throw std::runtime_error("No se pudo cargar la textura de la mira");
        }
        sprite.setTexture(texture);
        sprite.setPosition(startX, startY);
        isFollowing = true;
        hasShot = false;
    }

    void update(const sf::Vector2f& playerPos) {
        if (isFollowing) {
            position = playerPos;
            sprite.setPosition(position);

            if (followClock.getElapsedTime().asSeconds() >= 5) {
                isFollowing = false;
                shootClock.restart();
            }
        } else if (!hasShot && shootClock.getElapsedTime().asSeconds() >= 1) {
            hasShot = true;
            // Lógica de disparo (puede ser crear un proyectil)
        }
    }

    void draw(sf::RenderWindow& window) {
        window.draw(sprite);
    }

    sf::FloatRect getBounds() {
        return sprite.getGlobalBounds();
    }

    bool didShoot() const { return hasShot; }
};

#endif

