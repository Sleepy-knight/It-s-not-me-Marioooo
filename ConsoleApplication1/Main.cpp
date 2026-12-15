#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <vector>
#include <sstream>
#include <string>
#include <fstream>
#include <iomanip>

using namespace std;
using namespace sf;

void animation(float& timer, float dt, int& counter, Sprite& sprite, int framecount, int framewidth, int framehight, int yOffset)
{
    timer += dt;
    if (timer >= 0.17f)
    {
        timer = 0.f;
        counter = (counter + 1) % framecount;
        sprite.setTextureRect(IntRect(counter * framewidth, yOffset, framewidth, framehight));
    }
}

int main()
{
    RenderWindow window(VideoMode(1366, 768), "sfml works");
    window.setFramerateLimit(60);
    Event event;

    Clock gameclock;
    float dt = 0.f;

    Texture stageTex;
    stageTex.loadFromFile("stage_elemnts.png");

    Sprite stage;
    stage.setTexture(stageTex);
    float scaleFactor = 768.f / stageTex.getSize().y;
    stage.setScale(scaleFactor, scaleFactor);
    stage.setPosition(0.f, 0.f);

    float stageWidth = stage.getGlobalBounds().width;
    if (stageWidth < 10100.f)
        stageWidth = 10100.f;

    Texture background;
    background.loadFromFile("background.jpg");
    background.setRepeated(true);

    Sprite bg;
    bg.setTexture(background);
    bg.setTextureRect(IntRect(0, 0, static_cast<int>(stageWidth / 1.9f) + 1366, background.getSize().y));
    bg.setPosition(0.f, 0.f);
    bg.setScale(1.9f, 1.f);

    View camera(FloatRect(0.f, 0.f, 1366.f, 768.f));

    Texture mario;
    mario.loadFromFile("mario walk animation.png");

    Texture jump;
    jump.loadFromFile("mario jump.png");

    Texture victory;
    victory.loadFromFile("mario_victory(i think).png");

    Texture death;
    death.loadFromFile("mario_death(i think).png");

    int frameW = mario.getSize().x / 3;
    int frameH = mario.getSize().y;

    float groundY = 620.f;

    Sprite player;
    player.setTexture(mario);
    player.setTextureRect(IntRect(2 * frameW, 0, frameW, frameH));
    player.setOrigin(frameW / 2.f, frameH / 2.f);
    player.setScale(2.f, 2.f);
    player.setPosition(200.f, groundY);

    Texture goombaTex;
    goombaTex.loadFromFile("gomba.png");

    int goombaFrameW = goombaTex.getSize().x / 3;
    int goombaFrameH = goombaTex.getSize().y;
    float goombaScale = 0.3f;

    Sprite goomba;
    goomba.setTexture(goombaTex);
    goomba.setTextureRect(IntRect(0, 0, goombaFrameW, goombaFrameH));
    goomba.setOrigin(goombaFrameW / 2.f, goombaFrameH / 2.f);
    goomba.setScale(goombaScale, goombaScale);
    goomba.setPosition(2000.f, groundY);

    float goombaAnimTimer = 0.f;
    int goombaAnimCounter = 0;

    float velocityY = 0.f;
    const float gravity = 0.8f;
    const float jumpForce = -16.f;
    bool isOnGround = true;
    bool isVictory = false;
    Clock victoryClock;
    bool isDead = false;
    Clock deathClock;

    float animTimer = 0.f;
    int animCounter = 0;

    RectangleShape mariohb(Vector2f(20.f, 20.f));
    mariohb.setOrigin(mariohb.getSize().x / 2.f, mariohb.getSize().y / 2.f);
    mariohb.setPosition(player.getPosition());

    while (window.isOpen())
    {
        dt = gameclock.restart().asSeconds();

        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();
        }

        if (isDead)
        {
            if (deathClock.getElapsedTime().asSeconds() >= 2.f)
                window.close();
        }
        else if (isVictory)
        {
            if (victoryClock.getElapsedTime().asSeconds() >= 3.f)
                window.close();
        }
        else
        {
            if (Keyboard::isKeyPressed(Keyboard::Up) && isOnGround)
            {
                velocityY = jumpForce;
                isOnGround = false;
            }

            bool isMoving = false;

            if (Keyboard::isKeyPressed(Keyboard::Left))
            {
                player.move(-4.f, 0.f);
                player.setScale(2.f, 2.f);
                isMoving = true;
            }
            else if (Keyboard::isKeyPressed(Keyboard::Right))
            {
                player.move(4.f, 0.f);
                player.setScale(-2.f, 2.f);
                isMoving = true;
            }

            if (player.getPosition().x < 30.f)
                player.setPosition(30.f, player.getPosition().y);
            if (player.getPosition().x > stageWidth - 30.f)
                player.setPosition(stageWidth - 30.f, player.getPosition().y);

            if (player.getPosition().x >= 10000.f)
            {
                isVictory = true;
                victoryClock.restart();
            }

            velocityY += gravity;
            player.move(0.f, velocityY);

            if (player.getPosition().y >= groundY)
            {
                player.setPosition(player.getPosition().x, groundY);
                velocityY = 0.f;
                isOnGround = true;
            }

            mariohb.setPosition(player.getPosition());

            goomba.move(-2.f, 0.f);
            animation(goombaAnimTimer, dt, goombaAnimCounter, goomba, 2, goombaFrameW, goombaFrameH, 0);

            if (goomba.getPosition().x < -50.f)
                goomba.setPosition(2000.f, groundY);

            if (!isVictory && mariohb.getGlobalBounds().intersects(goomba.getGlobalBounds()))
            {
                isDead = true;
                deathClock.restart();
                player.setTexture(death, true);
                player.setOrigin(death.getSize().x / 2.f, death.getSize().y / 2.f);
            }
            else if (isVictory)
            {
                player.setTexture(victory, true);
                player.setOrigin(victory.getSize().x / 2.f, victory.getSize().y / 2.f);
            }
            else if (!isOnGround)
            {
                player.setTexture(jump, true);
                player.setOrigin(jump.getSize().x / 2.f, jump.getSize().y / 2.f);
            }
            else
            {
                player.setTexture(mario);
                player.setOrigin(frameW / 2.f, frameH / 2.f);

                if (isMoving)
                {
                    player.setTextureRect(IntRect(animCounter * frameW, 0, frameW, frameH));
                    animation(animTimer, dt, animCounter, player, 3, frameW, frameH, 0);
                }
                else
                {
                    animCounter = 0;
                    animTimer = 0.f;
                    player.setTextureRect(IntRect(2 * frameW, 0, frameW, frameH));
                }
            }
        }

        float camX = player.getPosition().x;
        if (camX < 683.f)
            camX = 683.f;
        if (camX > stageWidth - 683.f)
            camX = stageWidth - 683.f;
        camera.setCenter(camX, 384.f);
        window.setView(camera);

        window.clear();
        window.draw(bg);
        window.draw(stage);
        window.draw(goomba);
        window.draw(player);
        window.display();
    }

    return 0;
}