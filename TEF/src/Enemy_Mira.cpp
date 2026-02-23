#include "Enemy_Mira.h"
#include <cmath>

Enemy_Mira::Enemy_Mira(float windowWidth, float windowHeight) {
    if (!miraTexture.loadFromFile("mira.png")) {
        throw std::runtime_error("Error al cargar la textura de la mira.");
    }

    miraSprite.setTexture(miraTexture);
    miraSprite.setScale(0.3f, 0.3f);
    miraSprite.setPosition(windowWidth / 2, windowHeight / 2);

    srand(static_cast<unsigned>(time(0)));

    visible = false;
    shooting = false;
    waiting = false;
    disappearTime = rand() % 14 + 7;

    // Cargar sonido de disparo
    if (!shootBuffer.loadFromFile("disparo.mp3")) {
        throw std::runtime_error("Error al cargar el sonido de disparo.");
    }
    shootSound.setBuffer(shootBuffer);
}

void Enemy_Mira::update(sf::Vector2f playerPosition) {
    if (!visible && appearClock.getElapsedTime().asSeconds() >= disappearTime) {
        visible = true;
        shooting = false;
        waiting = false;
        appearClock.restart();
    }

    if (visible) {
        sf::Vector2f currentPos = miraSprite.getPosition();
        float speed = 0.02f;

        if (!waiting) {
            sf::Vector2f direction = playerPosition - currentPos;
            float distance = std::sqrt(direction.x * direction.x + direction.y * direction.y);

            if (distance < 20.0f) {
                waiting = true;
                waitClock.restart();
            } else {
                sf::Vector2f newPos = currentPos + direction * speed;
                miraSprite.setPosition(newPos);
            }
        }

        // Espera antes de disparar
        if (waiting && waitClock.getElapsedTime().asSeconds() >= 1.5f) {
            shooting = true;
            waitClock.restart();
            shootSound.play();  // 🔊 Reproducir sonido de disparo
        }

        // Desaparece después del disparo
        if (shooting && waitClock.getElapsedTime().asSeconds() >= 0.2) {
            visible = false;
            disappearTime = rand() % 14 + 7;
            disappearClock.restart();
            miraSprite.setPosition(-100, -100);  // Mueve la mira fuera de la pantalla
        }
    }
}

void Enemy_Mira::reset(float windowWidth, float windowHeight) {
    visible = false;
    shooting = false;
    waiting = false;
    disappearTime = rand() % 14 + 7;
    appearClock.restart();
}

bool Enemy_Mira::hasShotPlayer(const sf::Sprite& player) {
    if (shooting) {
        sf::FloatRect miraBounds = miraSprite.getGlobalBounds();
        sf::FloatRect playerBounds = player.getGlobalBounds();

        sf::FloatRect adjustedBounds = miraBounds;
        adjustedBounds.width *= 0.8f;  // Reducir el ancho al 80%
        adjustedBounds.height *= 0.8f; // Reducir el alto al 80%
        adjustedBounds.left += (miraBounds.width - adjustedBounds.width) / 2; // Centrar la caja ajustada
        adjustedBounds.top += (miraBounds.height - adjustedBounds.height) / 2;



        return miraBounds.intersects(playerBounds);
    }
    return false;
}

sf::Sprite Enemy_Mira::getSprite() const {
    return miraSprite;
}

bool Enemy_Mira::isVisible() const {
    return visible;
}


