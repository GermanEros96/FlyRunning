#ifndef POWERUP_H
#define POWERUP_H
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>

class PowerUp : public sf::Drawable {
private:
    sf::Sprite _sprite;
    sf::Texture _texture;
    bool isActive;
    float speed;
    sf::SoundBuffer timeSoundBuffer;
    sf::Sound timeSound;
    bool shouldPlaySound;

public:
    PowerUp(float windowWidth, float windowHeight);

    void update();
    bool checkCollision(const sf::Sprite& player);
    void reset(float windowWidth, float windowHeight); // Nueva función para reaparecer
    bool isActivePowerUp() const;
    void playsound();
    void stopsound();

protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};

#endif // POWERUP_H
