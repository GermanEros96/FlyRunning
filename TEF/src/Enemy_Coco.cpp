#include "Enemy_Coco.h"
#include <iostream>

Enemy_Coco::Enemy_Coco(float windowWidth, float windowHeight)
{

    if (!texture.loadFromFile("coco.png"))
    {
        std::cerr << "Error al cargar la textura del enemigo." << std::endl;
    }

    sprite.setTexture(texture);
    sprite.setScale(0.45f, 0.45f);
    reset(windowWidth);
    lastResetTime = (0.0f);
    speed = 3.0f;
}

void Enemy_Coco::update()
{

    speed += 0.05f;
    sprite.move(0, speed);

    if (sprite.getPosition().y > 600)
    {
        float elapsedTime = clock.getElapsedTime().asSeconds();
        if (elapsedTime - lastResetTime >= (rand() % 11 + 7))    // Intervalo entre 7 y 18 segundos
        {
            reset(900); // Reposicionar desde arriba
            lastResetTime = elapsedTime;  // Actualiza el último tiempo de reset
        }
    }
}

void Enemy_Coco::reset(float windowWidth)
{
    float randomX = static_cast<float>(rand() % static_cast<int>(windowWidth - sprite.getGlobalBounds().width));
    sprite.setPosition(randomX, -sprite.getGlobalBounds().height);
    speed = 4.0f;
}

bool Enemy_Coco::checkCollision(const sf::Sprite& player)
{
    return sprite.getGlobalBounds().intersects(player.getGlobalBounds());
}

sf::Sprite Enemy_Coco::getSprite() const
{
    return sprite;
}
