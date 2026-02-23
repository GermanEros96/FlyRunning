#ifndef MAIN_MENU_H
#define MAIN_MENU_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

class MainMenu
{

private:
    sf::RenderWindow& window;
    sf::Font font;
    sf::Text opciones[3];
    sf::Music menuMusic;
    sf::Texture tituloTexture;
    sf::Sprite tituloSprite;
    sf::Text copyrightText;

    //Submenu dentro del menu ----------------------------------


    int opcionSeleccionada;
    bool mostrarOpciones(sf::RenderWindow& window);
    int volumenSonido = 100;
    bool sonidoFX = true;
    int dificultad = 1;

public:
    MainMenu(sf::RenderWindow& window);
    bool mostrarMenu(sf::RenderWindow& window);
};

#endif

