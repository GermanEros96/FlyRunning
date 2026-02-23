#include "Enemy.h"
#include <cstdlib>  // Para rand()
#include <ctime>    // Para srand()
#include <iostream>
#include <SFML/Graphics.hpp>

Enemy::Enemy(float windowWidth, float windowHeight) {
    // Dimensiones del sprite y configuración de animación
    spriteWidth = 115;   // ANCHO134 px por sprite
    spriteHeight = 97.75;  // ALTO  134.5 px por sprite
    numColumns = 3;
    numRows = 4;
    totalFrames = 10;  // Ahora contamos los 9 completos + 1 extra en la última fila
    currentFrame = 0; // Iniciar en el primer frame

    // Cargar textura del enemigo
    if (!_texture.loadFromFile("enemy_sprite.png")) {
        std::cerr << "Error al cargar la textura del enemigo." << std::endl;
    }
    _sprite.setTexture(_texture);
    _sprite.setScale(1.2f, 1.2f);
    _sprite.setPosition(300, 290);
    _sprite.setTextureRect(sf::IntRect(0, 0, spriteWidth, spriteHeight)); // Primer frame

    speed = 3.5f;
    isActive = true;

    // Posición inicial aleatoria
    float randomY = static_cast<float>(rand() % static_cast<int>(windowHeight - _sprite.getGlobalBounds().height));
    _sprite.setPosition(windowWidth, randomY);

    animationClock.restart();
}

void Enemy::update() {
    if (isActive) {
        _sprite.move(-speed, 0);

        // Control de animación (cambia cada 100ms)
        if (animationClock.getElapsedTime().asMilliseconds() > 70) {
            animate();
            animationClock.restart();
        }

        // Si el enemigo sale de la pantalla, se resetea
        if (_sprite.getPosition().x + _sprite.getGlobalBounds().width < 0) {
            reset(900, 600);
        }
    }
}

void Enemy::animate() {

    currentFrame = (currentFrame + 1) % totalFrames;

    int col, row;
    if (currentFrame < 9) {
        col = currentFrame % numColumns;
        row = currentFrame / numColumns;
    } else {
        col = 0;
        row = 3;
    }

    int marginX = 0;
    int marginY = 0;

    if (currentFrame >= 1 && currentFrame <= 10) {
        marginX = 9;
        marginY = 9;
    }

    _sprite.setTextureRect(sf::IntRect(
        col * spriteWidth + marginX,
        row * spriteHeight + marginY,
        spriteWidth - 2 * marginX,
        spriteHeight - 2 * marginY
    ));
}



bool Enemy::checkCollision(const sf::Sprite& player) {
    if (isActive && _sprite.getGlobalBounds().intersects(player.getGlobalBounds())) {
        isActive = false;
        return true;
    }
    return false;
}

void Enemy::reset(float windowWidth, float windowHeight) {
    isActive = true;
    float randomY = static_cast<float>(rand() % static_cast<int>(windowHeight - _sprite.getGlobalBounds().height));
    _sprite.setPosition(windowWidth, randomY);
}

bool Enemy::isActiveEnemy() const {
    return isActive;
}

void Enemy::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    if (isActive) {
        target.draw(_sprite, states);
    }
}

void Enemy::setSpeed( float speed){

    this->speed = speed;

}

float Enemy::getSpeed(){

    return this->speed;

}

