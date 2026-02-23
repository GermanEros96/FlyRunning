#include "../include/MainMenu.h"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>

MainMenu::MainMenu(sf::RenderWindow& window) : window(window), opcionSeleccionada(0)
{
    // Cargar fuente
    if (!font.loadFromFile("Besty Beige.ttf"))
    {
        std::cerr << "Error al cargar la fuente" << std::endl;
    }

    // Cargar imagen del título
    if (!tituloTexture.loadFromFile("titulo.png"))
    {
        std::cerr << "Error al cargar la imagen del título" << std::endl;
    }
    tituloSprite.setTexture(tituloTexture);
    tituloSprite.setPosition(150, 100);
    tituloSprite.setScale(0.7, 0.7);

    // Configurar opciones del menú principal
    std::string opcionesTexto[] = { "JUGAR", "OPCIONES", "SALIR" };
    for (int i = 0; i < 3; i++)
    {
        opciones[i].setFont(font);
        opciones[i].setString(opcionesTexto[i]);
        opciones[i].setCharacterSize(30);
        opciones[i].setPosition(350, 400 + i * 50);
    }

    // Cargar la música del menú
    if (!menuMusic.openFromFile("Title_Theme.ogg"))
    {
        std::cerr << "Error al cargar la música del menú" << std::endl;
    }
    menuMusic.setLoop(true);
    menuMusic.play();
}

bool MainMenu::mostrarMenu(sf::RenderWindow& window)
{
    // Cargar el fondo
    sf::Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile("fondo.png"))
    {
        std::cerr << "Error al cargar la textura de fondo" << std::endl;
        return false;
    }
    sf::Sprite backgroundSprite1;
    backgroundSprite1.setTexture(backgroundTexture);
    backgroundSprite1.setScale(
        static_cast<float>(window.getSize().x) / backgroundTexture.getSize().x,
        static_cast<float>(window.getSize().y) / backgroundTexture.getSize().y
    );

    // Crear el texto del copyright en la parte inferior derecha

    copyrightText.setFont(font);
    copyrightText.setString(" @ German Chiozzini");
    copyrightText.setCharacterSize(18);
    copyrightText.setFillColor(sf::Color::White);

    // Posicionar el texto en la parte inferior derecha
    copyrightText.setPosition(window.getSize().x - copyrightText.getLocalBounds().width - 10,
                              window.getSize().y - copyrightText.getLocalBounds().height - 10);

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
                return false; // Salir del menú y cerrar la ventana
            }

            if (event.type == sf::Event::KeyPressed)
            {
                if (event.key.code == sf::Keyboard::Up && opcionSeleccionada > 0)
                {
                    opcionSeleccionada--;
                }
                if (event.key.code == sf::Keyboard::Down && opcionSeleccionada < 2)
                {
                    opcionSeleccionada++;
                }

                if (event.key.code == sf::Keyboard::Enter)
                {
                    if (opcionSeleccionada == 0)
                    {
                        // Acción para "JUGAR"
                        return true; // Inicia el juego
                    }
                    if (opcionSeleccionada == 1)
                    {
                        // Mostrar menú de opciones
                        if (!mostrarOpciones(window))
                        {
                            return false; // Cierra el juego si es necesario
                        }
                    }
                    if (opcionSeleccionada == 2)
                    {
                        // Acción para "SALIR"
                        window.close();
                        return false;
                    }
                }
            }
        }

        // Dibujar elementos del menú principal
        window.clear();
        window.draw(backgroundSprite1);
        window.draw(tituloSprite);
        for (int i = 0; i < 3; i++)
        {
            if (i == opcionSeleccionada)
            {
                opciones[i].setFillColor(sf::Color::Red);
            }
            else
            {
                opciones[i].setFillColor(sf::Color::White);
            }
            window.draw(opciones[i]);
        }

        window.draw(copyrightText);
        window.display();
    }

    return false;
}

bool MainMenu::mostrarOpciones(sf::RenderWindow& window)
{

    sf::Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile("fondo.png"))
    {
        std::cerr << "Error al cargar la textura de fondo" << std::endl;
        return false;
    }
    sf::Sprite backgroundSprite1;
    backgroundSprite1.setTexture(backgroundTexture);
    backgroundSprite1.setScale(
        static_cast<float>(window.getSize().x) / backgroundTexture.getSize().x,
        static_cast<float>(window.getSize().y) / backgroundTexture.getSize().y
    );

    std::string opcionesTexto[] =
    {
        "SONIDO: " + std::to_string(volumenSonido),
        "SONIDO FX: " + std::string(sonidoFX ? "ON" : "OFF"),
        "DIFICULTAD: " + std::string(dificultad == 0 ? "FACIL" : dificultad == 1 ? "MEDIO" : "DIFICIL"),
        "SALIR"
    };

    int opcionSeleccionadaOpciones = 0;

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
                return false;
            }

            if (event.type == sf::Event::KeyPressed)
            {
                if (event.key.code == sf::Keyboard::Up && opcionSeleccionadaOpciones > 0)
                {
                    opcionSeleccionadaOpciones--;
                }
                if (event.key.code == sf::Keyboard::Down && opcionSeleccionadaOpciones < 3)
                {
                    opcionSeleccionadaOpciones++;
                }

                if (event.key.code == sf::Keyboard::Left)
                {
                    switch (opcionSeleccionadaOpciones)
                    {
                    case 0:
                        if (volumenSonido > 0) volumenSonido -= 10;
                        menuMusic.setVolume(volumenSonido);
                        break;
                    case 1:
                        sonidoFX = !sonidoFX;
                        break;
                    case 2:
                        if (dificultad > 0) dificultad--;
                        break;
                    }
                }

                if (event.key.code == sf::Keyboard::Right)
                {
                    switch (opcionSeleccionadaOpciones)
                    {
                    case 0:
                        if (volumenSonido < 100) volumenSonido += 10;
                        menuMusic.setVolume(volumenSonido);
                        break;
                    case 1:
                        sonidoFX = !sonidoFX;
                        break;
                    case 2:
                        if (dificultad < 2) dificultad++;
                        break;
                    }
                }

                if (event.key.code == sf::Keyboard::Enter && opcionSeleccionadaOpciones == 3)
                {
                    return true; // Volver al menú principal
                }
            }
        }

        // Actualizar y mostrar opciones del submenú
        opcionesTexto[0] = std::string("SONIDO: ") + std::to_string(volumenSonido);
        opcionesTexto[1] = std::string("SONIDO FX: ") + std::string(sonidoFX ? "ON" : "OFF");
        opcionesTexto[2] = std::string("DIFICULTAD: ") +
                           std::string(dificultad == 0 ? "FACIL" : (dificultad == 1 ? "MEDIO" : "DIFICIL"));
        opcionesTexto[3] = std::string("SALIR");


        sf::Text opcionesOpciones[4];
        for (int i = 0; i < 4; i++)
        {
            opcionesOpciones[i].setFont(font);
            opcionesOpciones[i].setString(opcionesTexto[i]);
            opcionesOpciones[i].setCharacterSize(30);
            opcionesOpciones[i].setPosition(300, 200 + i * 50);
            opcionesOpciones[i].setFillColor(i == opcionSeleccionadaOpciones ? sf::Color::Red : sf::Color::White);
        }

        window.clear();
        window.draw(backgroundSprite1);
        for (int i = 0; i < 4; i++)
        {
            window.draw(opcionesOpciones[i]);
        }
            window.draw(copyrightText);
        window.display();
    }

    return false;
}

