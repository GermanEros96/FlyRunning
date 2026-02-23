#ifndef ENEMY_COCO_H
#define ENEMY_COCO_H

#include <SFML/Graphics.hpp>

class Enemy_Coco
{

private:
    sf::Sprite sprite;
    sf::Texture texture;
    float speed;
    float lastResetTime;     // Tiempo del último reset del coco
    sf::Clock clock;         // Reloj para medir el tiempo transcurrido


public:
    Enemy_Coco(float windowWidth, float windowHeight);

    void update();
    void reset(float windowWidth);
    bool checkCollision(const sf::Sprite& player);
    sf::Sprite getSprite() const;

};

#endif // ENEMY_COCO_H

