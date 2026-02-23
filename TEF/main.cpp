#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include "include/MainMenu.h"
#include "PowerUp.h"
#include "Enemy.h"
#include "Enemy_Mira.h"
#include "Enemy_Coco.h"


enum GameState { Playing, GameOver, TimeOver, Pause };
GameState gameState = Playing;

using namespace std;

sf::FloatRect getCollisionBounds(const sf::Sprite& sprite, float marginX, float marginY)
{
    sf::FloatRect bounds = sprite.getGlobalBounds();
    bounds.left += marginX+20;
    bounds.top += marginY+10;
    bounds.width -= 4 * marginX;
    bounds.height -= 4 * marginY;
    return bounds;
}

 int main()
 {
    sf::RenderWindow window(sf::VideoMode({900, 600}), "Fly Running", sf::Style::Close);

    MainMenu menu(window);

    if(menu.mostrarMenu(window) == false)
    {
        return 0;
    }

    int metro = 0;
    int tiempo = 30;
    sf::Clock relojTiempo;
    sf::Clock timeOverClock;
    sf::Clock timeOverDisplayClock;
    sf::Clock powerUpMessageClock;
    int counter = 0;
    bool isPPressed = false;
    bool showPowerUpMessage = false;
    bool powerupActivate = false;


    // Crear textos
    sf::Font font;
    font.loadFromFile("Besty Beige.ttf");

    sf::Text m, t, powerUpText, pauseText;

    m.setFont(font);
    t.setFont(font);
    powerUpText.setFont(font);
    pauseText.setFont(font);

    m.setPosition(350, 0);
    t.setPosition(20, 0);

    powerUpText.setCharacterSize(20);
    powerUpText.setFillColor(sf::Color::Green);
    powerUpText.setString("+30 Seg");
    powerUpText.setPosition(20, 30);
    powerUpText.setStyle(sf::Text::Bold);

    pauseText.setCharacterSize(50);
    pauseText.setFillColor(sf::Color::Red);
    pauseText.setString("PAUSA");
    pauseText.setPosition(340, 250);

    // Texto de "TIME OVER"
    sf::Text timeOverText;
    timeOverText.setFont(font);
    timeOverText.setString("TIME OVER");
    timeOverText.setCharacterSize(50);
    timeOverText.setFillColor(sf::Color::Red);
    timeOverText.setPosition(300, 250);

    // Texto de "GAME OVER"
    sf::Text gameOverText;
    gameOverText.setFont(font);
    gameOverText.setString("GAME OVER");
    gameOverText.setCharacterSize(50);
    gameOverText.setFillColor(sf::Color::Red);
    gameOverText.setPosition(300, 250);

    // Sprite del personaje
    sf::Sprite Personaje;
    sf::Texture Personaje_texture;
    window.setFramerateLimit(60);
    Personaje.setScale(0.7f, 0.7f);
    Personaje.setPosition(100,290);

    int spriteWidth = 149, spriteHeight = 120, numColumns = 3, numRows = 3;

    if (!Personaje_texture.loadFromFile("ave_spritesheet.png"))
    {
        return -1;
    }

    Personaje.setTexture(Personaje_texture);
    Personaje.setTextureRect(sf::IntRect(0, 0, spriteWidth, spriteHeight));

    // Fondo
    sf::Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile("fondo.png"))
    {
        return -1;
    }

    sf::Sprite backgroundSprite1, backgroundSprite2;
    backgroundSprite1.setTexture(backgroundTexture);
    backgroundSprite2.setTexture(backgroundTexture);

    backgroundSprite1.setScale(
        static_cast<float>(window.getSize().x) / backgroundTexture.getSize().x,
        static_cast<float>(window.getSize().y) / backgroundTexture.getSize().y
    );
    backgroundSprite2.setScale(
        static_cast<float>(window.getSize().x) / backgroundTexture.getSize().x,
        static_cast<float>(window.getSize().y) / backgroundTexture.getSize().y
    );

    backgroundSprite1.setPosition(0, 0);
    backgroundSprite2.setPosition(window.getSize().x, 0);

    float backgroundSpeed = 2.0f;
    float backgroundDistance = 0;

    // **Inicializar Power Up**

    PowerUp powerUp(window.getSize().x, window.getSize().y);

    // **Inicializar Aguila enemiga**

    Enemy enemy1(window.getSize().x, window.getSize().y);
    Enemy enemy2(window.getSize().x, window.getSize().y);
    Enemy enemy3(window.getSize().x, window.getSize().y -10);

    //Inicializacion de la mira

    Enemy_Mira mira(window.getSize().x, window.getSize().y);

    //Inicializacion del coco

    Enemy_Coco coco(window.getSize().x, window.getSize().y);

    // Variables de temporizadores

    sf::Clock enemy1Timer;
    sf::Clock enemy2Timer;



    // *******************************  BUCLE PRINCIPAL  **************************************
    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }

            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::P)
            {
                if (gameState == Playing && !isPPressed)
                {
                    gameState = Pause;
                    isPPressed = true;
                }
                else if (gameState == Pause && !isPPressed)
                {
                    gameState = Playing;
                    isPPressed = true;
                }
            }

            if (event.type == sf::Event::KeyReleased && event.key.code == sf::Keyboard::P)
            {
                isPPressed = false;
            }
        }







// ------------------------------ ESTADO PLAYING ----------------------------------









        if (gameState == Playing)
        {


            if (relojTiempo.getElapsedTime().asSeconds() >= 1)
            {
                tiempo--;
                relojTiempo.restart();
                if (tiempo <= 0)
                {
                    gameState = TimeOver;
                    timeOverDisplayClock.restart();
                }
            }

            counter++;
            backgroundDistance += backgroundSpeed / 130;
            metro = static_cast<int>(backgroundDistance);



 // -----------------------------------** NIVELES ** ---------------------------------------------------

            /*
             A MEDIDA QUE EL JUGADOR AVANCE. AUMENTA LA VELOCIDAD, SE RENDERIZAN MAS ENEMIGOS. VAN APARECIENDO NUEVOS OBSTACULOS
            */

            //NIVEL 1

            if (metro >0 && metro < 100)
            {
                if (backgroundSpeed <= 3.0f)
                {
                    enemy1.setSpeed(enemy1.getSpeed() + 0.003f);
                    backgroundSpeed += 0.001f;

                }
            }

            // NIVEL 2

            if (metro >= 100 && metro < 250)
            {
                if (backgroundSpeed <= 6.0f)
                {
                    enemy2.setSpeed(enemy2.getSpeed() + 0.002f);
                    backgroundSpeed += 0.001f;


                }

            }
            // NIVEL 3

            if (metro >= 250 && metro < 500)
            {
                if (backgroundSpeed <= 9.0f)
                {
                    backgroundSpeed += 0.001f;
                }
            }


            // NIVEL 4

            if (metro >= 500 && metro < 800)
            {
                if (backgroundSpeed <= 12.0f)
                {

                    backgroundSpeed += 0.001f;  // Incremento gradual
                    enemy3.setSpeed(enemy3.getSpeed() + 0.002f);
                }
            }

            // NIVEL 5

            if (metro >= 800)
            {
                if (backgroundSpeed <= 15.0f)
                {

                    backgroundSpeed += 0.001f;  // Incremento gradual

                }
            }

// -------------------------------------------------------------------------------------------------------------
            backgroundSprite1.move(-backgroundSpeed, 0);
            backgroundSprite2.move(-backgroundSpeed, 0);

            if (backgroundSprite1.getPosition().x + window.getSize().x < 0)
            {
                backgroundSprite1.setPosition(backgroundSprite2.getPosition().x + window.getSize().x, 0);
            }
            if (backgroundSprite2.getPosition().x + window.getSize().x < 0)
            {
                backgroundSprite2.setPosition(backgroundSprite1.getPosition().x + window.getSize().x, 0);
            }

            int totalSprites = numColumns * numRows;
            int spriteIndex = (counter / 4) % totalSprites;
            int col = spriteIndex % numColumns;
            int row = spriteIndex / numColumns;
            Personaje.setTextureRect(sf::IntRect(col * spriteWidth, row * spriteHeight, spriteWidth, spriteHeight));





// ------------------------------ POWER UP "TIEMPO" -------------------------------
            powerUp.update();

            if (tiempo <= 10)
            {
                if (!powerupActivate)
                {
                    powerupActivate = true;
                    powerUp.reset(window.getSize().x, window.getSize().y);
                    powerUp.playsound();
                }

//  ----------------  GENERAR TIEMPO ALEATORIO  ------------------------


                if (powerUp.checkCollision(Personaje))
                {
                    int randomTime = (rand() % 7 + 1) * 5;

                    tiempo += randomTime;

                    powerUpText.setString("+" + std::to_string(randomTime) + " Seg");

                    powerUp.reset(window.getSize().x, window.getSize().y);
                    showPowerUpMessage = true;
                    powerUpMessageClock.restart();
                }
            }
            else
            {

                if (powerupActivate)
                {
                    powerupActivate = false;
                    powerUp.reset(window.getSize().x, window.getSize().y);
                }
            }







//  ------------------------    RENDERIZACION DE ENEMIGOS  -----------------------


            enemy1.update();

            if(metro >= 100 )
            {

                enemy2.update();

            }

            if(metro >= 250 )
            {

                enemy3.update();

            }

            if(metro >= 75 )
            {

                coco.update();

            }




// -------------------------   **Verificar colisión con Enemigos** ---------------------------------






            if (getCollisionBounds(Personaje, 10, 10).intersects(getCollisionBounds(enemy1.getSprite(), 10, 10)))
            {
                gameState = GameOver;
                timeOverDisplayClock.restart();
            }

            if (metro >= 100)
            {
                if (getCollisionBounds(Personaje, 10, 10).intersects(getCollisionBounds(enemy2.getSprite(), 10, 10)))
                {
                    gameState = GameOver;
                    timeOverDisplayClock.restart();
                }
            }
            if (metro >= 250)
            {
                if (getCollisionBounds(Personaje, 10, 10).intersects(getCollisionBounds(enemy3.getSprite(), 10, 10)))
                {
                    gameState = GameOver;
                    timeOverDisplayClock.restart();
                }
            }

            if (metro >= 75)
            {

                if (getCollisionBounds(Personaje, 10, 10).intersects(getCollisionBounds(coco.getSprite(), 10, 10)))
                {
                    gameState = GameOver;
                    timeOverDisplayClock.restart();
                }
            }

        }

//  ------------------------    PERSONAJE Y LIMITES DEL PERSONAJE EN LA VENTANA  -----------------------




        if (gameState != Pause)
        {

            // ARRIBA
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
            {
                if (Personaje.getPosition().y > 0)
                    Personaje.move(0, -2.4);
            }

            //ABAJO
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
            {

                if (Personaje.getPosition().y + Personaje.getGlobalBounds().height < window.getSize().y)
                    Personaje.move(0, 2.4);
            }

            //IZQUIERDA
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
            {
                if (Personaje.getPosition().x > 0)
                    Personaje.move(-2.4, 0);
            }

            //DERECHA
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
            {
                if (Personaje.getPosition().x + Personaje.getGlobalBounds().width < window.getSize().x)
                    Personaje.move(2.4, 0);
            }
        }






// ----------------------- RENDERIZACION EN EL JUEGO -----------------------------------





        window.clear();
        window.draw(backgroundSprite1);
        window.draw(backgroundSprite2);

        if (gameState != Pause && gameState != TimeOver && gameState != GameOver)
        {

            window.draw(Personaje);
            window.draw(enemy1);

            if(metro >= 75 )
            {

                window.draw(coco.getSprite());

            }

            if(metro >=100)
            {

                window.draw(enemy2);

            }

            if(metro >=250)
            {

                window.draw(enemy3);

            }


            if (metro >= 150)
            {
                mira.update(Personaje.getPosition());
                if (mira.isVisible())
                {


                    window.draw(mira.getSprite());
                }

                if (mira.hasShotPlayer(Personaje))
                {
                    gameState = GameOver;
                    timeOverDisplayClock.restart();
                }
            }



            if(powerupActivate)
            {
                window.draw(powerUp);

                if(tiempo > 10)
                {

                    powerupActivate = false;
                    powerUp.stopsound();

                }
            }

        }
        t.setString("Tiempo : " + std::to_string(tiempo));
        m.setString("Metros : " + std::to_string(metro));

        if (gameState != TimeOver && gameState != GameOver)
        {
            window.draw(t);
        }
        window.draw(m);

        if (showPowerUpMessage)
        {
            window.draw(powerUpText);
            if (powerUpMessageClock.getElapsedTime().asSeconds() >= 1)
            {
                showPowerUpMessage = false;
            }
        }

        if (gameState == Pause)
        {
            window.draw(pauseText);
        }



//------------------------------- TIME OVER --------------------------------


        if (gameState == TimeOver)
        {
            window.draw(timeOverText);

            if (timeOverDisplayClock.getElapsedTime().asSeconds() >= 5)
            {
                metro = 0;
                tiempo = 30;
                backgroundDistance = 0;
                backgroundSpeed = 2.0f;
                Personaje.setPosition(100, 290);

                powerUp.reset(window.getSize().x, window.getSize().y); // **Resetear el Power Up**
                enemy1.reset(window.getSize().x, window.getSize().y); // Resetea el enemigo
                enemy2.reset(window.getSize().x, window.getSize().y);
                enemy3.reset(window.getSize().x, window.getSize().y);
                enemy2Timer.restart();
                enemy1.setSpeed(2.0f);
                enemy2.setSpeed(2.0f);
                enemy3.setSpeed(2.0f);
                backgroundSprite1.setColor(sf::Color(255, 255, 255, 255)); // Volver al color original
                backgroundSprite2.setColor(sf::Color(255, 255, 255, 255)); // Volver al color original

                mira.reset(window.getSize().x, window.getSize().y);
                coco.reset(window.getSize().y);

                if (menu.mostrarMenu(window) == false)
                {
                    return 0;
                }
                gameState = Playing;
            }
        }

//------------------------------------- GAME OVER -------------------------------------------------------

        if (gameState == GameOver)
        {
            window.draw(gameOverText);

            if (timeOverDisplayClock.getElapsedTime().asSeconds() >= 5)
            {
                metro = 0;
                tiempo = 30;
                backgroundDistance = 0;
                backgroundSpeed = 2.0f;
                Personaje.setPosition(100, 290);

                powerUp.reset(window.getSize().x, window.getSize().y);
                enemy1.reset(window.getSize().x, window.getSize().y);
                enemy2.reset(window.getSize().x, window.getSize().y);
                enemy3.reset(window.getSize().x, window.getSize().y);
                enemy2Timer.restart();
                enemy1.setSpeed(2.0f);
                enemy2.setSpeed(2.0f);
                enemy3.setSpeed(2.0f);

                backgroundSprite1.setColor(sf::Color(255, 255, 255, 255)); // Volver al color original
                backgroundSprite2.setColor(sf::Color(255, 255, 255, 255)); // Volver al color original

                mira.reset(window.getSize().x, window.getSize().y);
                coco.reset(window.getSize().y);

                if (menu.mostrarMenu(window) == false)
                {
                    return 0;
                }
                gameState = Playing;
            }
        }

        window.display();
    }

    return 0;
}


