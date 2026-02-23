#ifndef MAINMENU_H
#define MAINMENU_H
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>

class MainMenu
{

    private:
    sf::RenderWindow& window;
    sf::Font font;
    sf::Texture tituloTexture;
    sf::Sprite tituloSprite;
    sf::Text opciones[3];
    sf::Music menuMusic;
    int opcionSeleccionada;

    public:

    MainMenu(sf::RenderWindow& window);
    bool mostrarMenu(sf::RenderWindow& window);
};

#endif // MAINMENU_H
