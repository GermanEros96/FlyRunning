#include "PowerUp.h"
#include <cstdlib>  // Para rand()
#include <ctime>    // Para srand()
#include <iostream>

PowerUp::PowerUp(float windowWidth, float windowHeight) {
    _texture.loadFromFile("time_sprite.png");
    _sprite.setTexture(_texture);

    speed = 4.0f;
    isActive = true;


    // Posición inicial aleatoria en la parte derecha de la pantalla
    float randomY = static_cast<float>(rand() % static_cast<int>(windowHeight - _sprite.getGlobalBounds().height));
    _sprite.setPosition(windowWidth, randomY);

    if (!timeSoundBuffer.loadFromFile("time_sound.mp3")) {
        std::cerr << "Error al cargar el sonido del reloj." << std::endl;
    }
    timeSound.setBuffer(timeSoundBuffer);
}

void PowerUp::update() {
    if (isActive) {
        _sprite.move(-speed, 0);

        // Si el PowerUp sale de la pantalla, se resetea automáticamente
        if (_sprite.getPosition().x + _sprite.getGlobalBounds().width < 0) {
            reset(900, 600); // Reiniciar en la parte derecha
        }
    }
}

bool PowerUp::checkCollision(const sf::Sprite& player) {
    if (isActive && _sprite.getGlobalBounds().intersects(player.getGlobalBounds())) {
        isActive = false;
        return true;
    }
    return false;
}

void PowerUp::reset(float windowWidth, float windowHeight) {
    isActive = true;
    float randomY = static_cast<float>(rand() % static_cast<int>(windowHeight - _sprite.getGlobalBounds().height));
    _sprite.setPosition(windowWidth, randomY);  // Colocarlo en el lado derecho


}

bool PowerUp::isActivePowerUp() const {
    return isActive;
}

void PowerUp::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    if (isActive) {
        target.draw(_sprite, states);
    }
}

void PowerUp::playsound(){

    timeSound.play();
}

void PowerUp::stopsound(){

    timeSound.stop();
}

