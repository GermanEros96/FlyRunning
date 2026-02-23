#ifndef ENEMY_H
#define ENEMY_H

#include <SFML/Graphics.hpp>

class Enemy : public sf::Drawable {
private:
    sf::Texture _texture;
    sf::Sprite _sprite;
    float speed;
    bool isActive;

    int spriteWidth, spriteHeight;
    int numColumns, numRows;
    int totalFrames;
    int currentFrame;
    sf::Clock animationClock;

    void animate();

public:
    Enemy(float windowWidth, float windowHeight);
    void update();
    bool checkCollision(const sf::Sprite& player);
    void reset(float windowWidth, float windowHeight);
    bool isActiveEnemy() const;
    void setSpeed(float speed);
    float getSpeed();
    const sf::Sprite& getSprite() const { return _sprite; }

protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};

#endif // ENEMY_H

