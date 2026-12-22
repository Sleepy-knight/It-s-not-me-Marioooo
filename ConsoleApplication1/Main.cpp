#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <sstream>
#include <string>
#include <fstream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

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
    srand(static_cast<unsigned int>(time(nullptr)));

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

    Texture sansTex;
    if (!sansTex.loadFromFile("sanss.png"))
        cout << "Failed to load sanss.png" << endl;

    float sansScale = (sansTex.getSize().y > 0) ? 180.f / sansTex.getSize().y : 1.f;
    Sprite sans;
    sans.setTexture(sansTex);
    sans.setOrigin(sansTex.getSize().x / 2.f, sansTex.getSize().y / 2.f);
    sans.setScale(sansScale, sansScale);

    Texture coin_move;
    coin_move.loadFromFile("coin animation.png");

    int coinFrameW = coin_move.getSize().x / 9;
    int coinFrameH = coin_move.getSize().y;
    float coinScale = (coinFrameH > 0) ? 45.f / coinFrameH : 1.f;

    float groundY = 620.f;

    Sprite coins[10];
    bool coinCollected[10] = { false };
    for (int i = 0; i < 10; i++)
    {
        coins[i].setTexture(coin_move);
        coins[i].setTextureRect(IntRect(0, 0, coinFrameW, coinFrameH));
        coins[i].setOrigin(coinFrameW / 2.f, coinFrameH / 2.f);
        coins[i].setScale(coinScale, coinScale);
        coins[i].setPosition(500.f + i * 900.f, groundY);
    }

    float coinAnimTimer = 0.f;
    int coinAnimCounter = 0;
    int coinsCollectedCount = 0;
    int score = 0;

    Font font;
    if (!font.loadFromFile("arial.ttf"))
        cout << "Failed to load arial.ttf" << endl;

    int gameState = 0;
    int menuSelection = 0;
    int pauseSelection = 0;
    int returnState = 0;

    RectangleShape menuOverlay(Vector2f(1366.f, 768.f));
    menuOverlay.setFillColor(Color(0, 0, 0, 140));

    string menuLabels[4] = { "Play", "Credits", "Options", "Exit" };
    Text menuItems[4];
    for (int i = 0; i < 4; i++)
    {
        menuItems[i].setFont(font);
        menuItems[i].setString(menuLabels[i]);
        menuItems[i].setCharacterSize(48);
        menuItems[i].setFillColor(Color::White);
        menuItems[i].setOutlineColor(Color::Black);
        menuItems[i].setOutlineThickness(3.f);
        FloatRect mBounds = menuItems[i].getLocalBounds();
        menuItems[i].setOrigin(mBounds.left + mBounds.width / 2.f, mBounds.top + mBounds.height / 2.f);
        menuItems[i].setPosition(683.f, 240.f + i * 95.f);
    }

    string pauseLabels[5] = { "Resume", "Start New Game", "Credits", "Options", "Exit" };
    Text pauseItems[5];
    for (int i = 0; i < 5; i++)
    {
        pauseItems[i].setFont(font);
        pauseItems[i].setString(pauseLabels[i]);
        pauseItems[i].setCharacterSize(48);
        pauseItems[i].setFillColor(Color::White);
        pauseItems[i].setOutlineColor(Color::Black);
        pauseItems[i].setOutlineThickness(3.f);
        FloatRect pBounds = pauseItems[i].getLocalBounds();
        pauseItems[i].setOrigin(pBounds.left + pBounds.width / 2.f, pBounds.top + pBounds.height / 2.f);
        pauseItems[i].setPosition(683.f, 214.f + i * 85.f);
    }

    Text optionsText;
    optionsText.setFont(font);
    optionsText.setString("Why would i give you any options ?? go play");
    optionsText.setCharacterSize(42);
    optionsText.setFillColor(Color::White);
    optionsText.setOutlineColor(Color::Black);
    optionsText.setOutlineThickness(3.f);
    FloatRect optBounds = optionsText.getLocalBounds();
    optionsText.setOrigin(optBounds.left + optBounds.width / 2.f, optBounds.top + optBounds.height / 2.f);
    optionsText.setPosition(683.f, 320.f);

    Text creditsText;
    creditsText.setFont(font);
    creditsText.setString("This game is made thanks to Sans");
    creditsText.setCharacterSize(46);
    creditsText.setFillColor(Color::White);
    creditsText.setOutlineColor(Color::Black);
    creditsText.setOutlineThickness(3.f);
    FloatRect cBounds = creditsText.getLocalBounds();
    creditsText.setOrigin(cBounds.left + cBounds.width / 2.f, cBounds.top + cBounds.height / 2.f);
    creditsText.setPosition(683.f, 300.f);

    Text creditsSubText;
    creditsSubText.setFont(font);
    creditsSubText.setString("Press V anytime to get sans help");
    creditsSubText.setCharacterSize(24);
    creditsSubText.setFillColor(Color::Cyan);
    creditsSubText.setOutlineColor(Color::Black);
    creditsSubText.setOutlineThickness(2.f);
    FloatRect csBounds = creditsSubText.getLocalBounds();
    creditsSubText.setOrigin(csBounds.left + csBounds.width / 2.f, csBounds.top + csBounds.height / 2.f);
    creditsSubText.setPosition(683.f, 365.f);

    Text backText;
    backText.setFont(font);
    backText.setString("Back");
    backText.setCharacterSize(58);
    backText.setFillColor(Color::Yellow);
    backText.setOutlineColor(Color::Black);
    backText.setOutlineThickness(3.f);
    FloatRect bBounds = backText.getLocalBounds();
    backText.setOrigin(bBounds.left + bBounds.width / 2.f, bBounds.top + bBounds.height / 2.f);
    backText.setPosition(683.f, 500.f);

    Text scoreText;
    scoreText.setFont(font);
    scoreText.setCharacterSize(32);
    scoreText.setFillColor(Color::White);
    scoreText.setOutlineColor(Color::Black);
    scoreText.setOutlineThickness(2.f);

    Text gameOverText;
    gameOverText.setFont(font);
    gameOverText.setString("GAME OVER");
    gameOverText.setCharacterSize(96);
    gameOverText.setFillColor(Color::Red);
    gameOverText.setOutlineColor(Color::Black);
    gameOverText.setOutlineThickness(4.f);
    FloatRect goBounds = gameOverText.getLocalBounds();
    gameOverText.setOrigin(goBounds.left + goBounds.width / 2.f, goBounds.top + goBounds.height / 2.f);

    Text victoryText;
    victoryText.setFont(font);
    victoryText.setString("VICTORY");
    victoryText.setCharacterSize(96);
    victoryText.setFillColor(Color::Green);
    victoryText.setOutlineColor(Color::Black);
    victoryText.setOutlineThickness(4.f);
    FloatRect vBounds = victoryText.getLocalBounds();
    victoryText.setOrigin(vBounds.left + vBounds.width / 2.f, vBounds.top + vBounds.height / 2.f);

    Text finalScoreText;
    finalScoreText.setFont(font);
    finalScoreText.setCharacterSize(52);
    finalScoreText.setFillColor(Color::White);
    finalScoreText.setOutlineColor(Color::Black);
    finalScoreText.setOutlineThickness(3.f);

    int frameW = mario.getSize().x / 3;
    int frameH = mario.getSize().y;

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
    bool isSansVictory = false;
    bool sansSpawned = false;
    float victoryTimer = 0.f;
    float sansTimer = 0.f;
    bool isDead = false;
    bool isGameOver = false;
    float goombaTimer = 0.f;
    float animTimer = 0.f;
    int animCounter = 0;

    RectangleShape mariohb(Vector2f(20.f, 20.f));
    mariohb.setOrigin(mariohb.getSize().x / 2.f, mariohb.getSize().y / 2.f);
    mariohb.setPosition(player.getPosition());

    SoundBuffer bg_musicBuffer;
    if (!bg_musicBuffer.loadFromFile("mariomusic.wav"))
        cout << "Failed to load mariomusic.wav" << endl;
    Sound bg_music;
    bg_music.setBuffer(bg_musicBuffer);
    bg_music.setLoop(true);

    SoundBuffer sansMusicBuffer;
    if (!sansMusicBuffer.loadFromFile("sans.wav"))
        cout << "Failed to load sans.wav" << endl;
    Sound sansMusic;
    sansMusic.setBuffer(sansMusicBuffer);
    sansMusic.setLoop(true);

    SoundBuffer deathSoundBuffer;
    if (!deathSoundBuffer.loadFromFile("Mario Death.wav"))
        cout << "Failed to load Mario Death.wav" << endl;
    Sound deathSound;
    deathSound.setBuffer(deathSoundBuffer);

    SoundBuffer gameOverSoundBuffer;
    if (!gameOverSoundBuffer.loadFromFile("mariogameover.wav"))
        cout << "Failed to load mariogameover.wav" << endl;
    Sound gameOverSound;
    gameOverSound.setBuffer(gameOverSoundBuffer);

    SoundBuffer jumpSoundBuffer;
    if (!jumpSoundBuffer.loadFromFile("mariojump.wav"))
        cout << "Failed to load mariojump.wav" << endl;
    Sound jumpSound;
    jumpSound.setBuffer(jumpSoundBuffer);

    SoundBuffer coinSoundBuffer;
    if (!coinSoundBuffer.loadFromFile("mario_coin_sound.wav"))
        cout << "Failed to load mario_coin_sound.wav" << endl;
    Sound coinSound;
    coinSound.setBuffer(coinSoundBuffer);

    while (window.isOpen())
    {
        dt = gameclock.restart().asSeconds();

        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();

            if (gameState == 0)
            {
                if (event.type == Event::KeyPressed)
                {
                    if (event.key.code == Keyboard::Up)
                        menuSelection = (menuSelection + 3) % 4;
                    else if (event.key.code == Keyboard::Down)
                        menuSelection = (menuSelection + 1) % 4;
                    else if (event.key.code == Keyboard::Return)
                    {
                        if (menuSelection == 0)
                        {
                            gameState = 1;
                            goombaTimer = 0.f;
                            gameclock.restart();
                            bg_music.play();
                        }
                        else if (menuSelection == 1)
                        {
                            returnState = 0;
                            gameState = 3;
                        }
                        else if (menuSelection == 2)
                        {
                            returnState = 0;
                            gameState = 2;
                        }
                        else if (menuSelection == 3)
                            window.close();
                    }
                }
            }
            else if (gameState == 2 || gameState == 3)
            {
                if (event.type == Event::KeyPressed && (event.key.code == Keyboard::Return || event.key.code == Keyboard::Escape))
                    gameState = returnState;
            }
            else if (gameState == 4)
            {
                if (event.type == Event::KeyPressed)
                {
                    if (event.key.code == Keyboard::Up)
                        pauseSelection = (pauseSelection + 4) % 5;
                    else if (event.key.code == Keyboard::Down)
                        pauseSelection = (pauseSelection + 1) % 5;
                    else if (event.key.code == Keyboard::Escape)
                    {
                        gameState = 1;
                        gameclock.restart();
                        if (bg_music.getStatus() == Sound::Paused)
                            bg_music.play();
                        if (sansMusic.getStatus() == Sound::Paused)
                            sansMusic.play();
                    }
                    else if (event.key.code == Keyboard::Return)
                    {
                        if (pauseSelection == 0)
                        {
                            gameState = 1;
                            gameclock.restart();
                            if (bg_music.getStatus() == Sound::Paused)
                                bg_music.play();
                            if (sansMusic.getStatus() == Sound::Paused)
                                sansMusic.play();
                        }
                        else if (pauseSelection == 1)
                        {
                            for (int i = 0; i < 10; i++)
                            {
                                coinCollected[i] = false;
                                coins[i].setTextureRect(IntRect(0, 0, coinFrameW, coinFrameH));
                            }
                            coinAnimTimer = 0.f;
                            coinAnimCounter = 0;
                            coinsCollectedCount = 0;
                            score = 0;

                            player.setTexture(mario);
                            player.setTextureRect(IntRect(2 * frameW, 0, frameW, frameH));
                            player.setOrigin(frameW / 2.f, frameH / 2.f);
                            player.setScale(2.f, 2.f);
                            player.setPosition(200.f, groundY);
                            mariohb.setPosition(player.getPosition());

                            goomba.setTextureRect(IntRect(0, 0, goombaFrameW, goombaFrameH));
                            goomba.setPosition(2000.f, groundY);
                            goombaAnimTimer = 0.f;
                            goombaAnimCounter = 0;
                            goombaTimer = 0.f;

                            velocityY = 0.f;
                            isOnGround = true;
                            isVictory = false;
                            isSansVictory = false;
                            sansSpawned = false;
                            victoryTimer = 0.f;
                            sansTimer = 0.f;
                            isDead = false;
                            isGameOver = false;
                            animTimer = 0.f;
                            animCounter = 0;

                            victoryText.setString("VICTORY");
                            victoryText.setCharacterSize(96);
                            FloatRect vResetBounds = victoryText.getLocalBounds();
                            victoryText.setOrigin(vResetBounds.left + vResetBounds.width / 2.f, vResetBounds.top + vResetBounds.height / 2.f);

                            sansMusic.stop();
                            deathSound.stop();
                            gameOverSound.stop();
                            jumpSound.stop();
                            coinSound.stop();
                            bg_music.stop();
                            bg_music.play();

                            gameState = 1;
                            gameclock.restart();
                        }
                        else if (pauseSelection == 2)
                        {
                            returnState = 4;
                            gameState = 3;
                        }
                        else if (pauseSelection == 3)
                        {
                            returnState = 4;
                            gameState = 2;
                        }
                        else if (pauseSelection == 4)
                            window.close();
                    }
                }
            }
            else if (gameState == 1)
            {
                if (event.type == Event::KeyPressed)
                {
                    if (event.key.code == Keyboard::Escape && !isDead)
                    {
                        gameState = 4;
                        pauseSelection = 0;
                        if (bg_music.getStatus() == Sound::Playing)
                            bg_music.pause();
                        if (sansMusic.getStatus() == Sound::Playing)
                            sansMusic.pause();
                    }
                    else if (event.key.code == Keyboard::V && !isDead && !isVictory)
                    {
                        isVictory = true;
                        isSansVictory = true;
                        sansSpawned = false;
                        score = 1;
                        victoryTimer = 0.f;
                        sansTimer = 0.f;
                        bg_music.stop();
                        sansMusic.play();
                        victoryText.setString("SANS HELP VICTORY");
                        victoryText.setCharacterSize(80);
                        FloatRect svBounds = victoryText.getLocalBounds();
                        victoryText.setOrigin(svBounds.left + svBounds.width / 2.f, svBounds.top + svBounds.height / 2.f);
                        finalScoreText.setString("Score: " + to_string(score));
                        FloatRect fsBounds = finalScoreText.getLocalBounds();
                        finalScoreText.setOrigin(fsBounds.left + fsBounds.width / 2.f, fsBounds.top + fsBounds.height / 2.f);
                    }
                }
            }
        }

        if (gameState == 1)
        {
            if (isDead)
            {
                if (!isGameOver)
                {
                    if (deathSound.getStatus() == Sound::Stopped)
                    {
                        isGameOver = true;
                        gameOverSound.play();
                    }
                }
                else
                {
                    if (gameOverSound.getStatus() == Sound::Stopped)
                        window.close();
                }
            }
            else if (isVictory)
            {
                victoryTimer += dt;
                int winPhase = static_cast<int>(victoryTimer) % 3;
                if (winPhase == 0)
                {
                    player.setTexture(mario);
                    player.setTextureRect(IntRect(2 * frameW, 0, frameW, frameH));
                    player.setOrigin(frameW / 2.f, frameH / 2.f);
                }
                else if (winPhase == 1)
                {
                    player.setTexture(jump, true);
                    player.setOrigin(jump.getSize().x / 2.f, jump.getSize().y / 2.f);
                }
                else
                {
                    player.setTexture(victory, true);
                    player.setOrigin(victory.getSize().x / 2.f, victory.getSize().y / 2.f);
                }

                if (isSansVictory)
                {
                    sansTimer += dt;
                    if (!sansSpawned || sansTimer >= 2.f)
                    {
                        float camX = player.getPosition().x;
                        if (camX < 683.f)
                            camX = 683.f;
                        if (camX > stageWidth - 683.f)
                            camX = stageWidth - 683.f;

                        float sansHalfW = sans.getGlobalBounds().width / 2.f;
                        float sansHalfH = sans.getGlobalBounds().height / 2.f;
                        int minX = static_cast<int>(camX - 683.f + sansHalfW);
                        int maxX = static_cast<int>(camX + 683.f - sansHalfW);
                        int minY = static_cast<int>(sansHalfH);
                        int maxY = static_cast<int>(768.f - sansHalfH);
                        float randX = (maxX > minX) ? static_cast<float>(minX + rand() % (maxX - minX + 1)) : camX;
                        float randY = (maxY > minY) ? static_cast<float>(minY + rand() % (maxY - minY + 1)) : 384.f;
                        sans.setPosition(randX, randY);
                        sansSpawned = true;
                        sansTimer = 0.f;
                    }
                }
            }
            else
            {
                if (Keyboard::isKeyPressed(Keyboard::Up) && isOnGround)
                {
                    velocityY = jumpForce;
                    isOnGround = false;
                    jumpSound.play();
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
                    victoryTimer = 0.f;
                    finalScoreText.setString("Score: " + to_string(score));
                    FloatRect fsBounds = finalScoreText.getLocalBounds();
                    finalScoreText.setOrigin(fsBounds.left + fsBounds.width / 2.f, fsBounds.top + fsBounds.height / 2.f);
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

                goombaTimer += dt;
                if (goombaTimer >= 30.f)
                {
                    goomba.setPosition(player.getPosition().x + 800.f, groundY);
                    goombaTimer = 0.f;
                }

                goomba.move(-2.f, 0.f);
                animation(goombaAnimTimer, dt, goombaAnimCounter, goomba, 2, goombaFrameW, goombaFrameH, 0);

                coinAnimTimer += dt;
                if (coinAnimTimer >= 0.1f)
                {
                    coinAnimTimer = 0.f;
                    coinAnimCounter = (coinAnimCounter + 1) % 9;
                }

                if (!isVictory)
                {
                    for (int i = 0; i < 10; i++)
                    {
                        if (!coinCollected[i])
                        {
                            coins[i].setTextureRect(IntRect(coinAnimCounter * coinFrameW, 0, coinFrameW, coinFrameH));
                            if (player.getGlobalBounds().intersects(coins[i].getGlobalBounds()))
                            {
                                coinCollected[i] = true;
                                score += 10;
                                coinsCollectedCount++;
                                coinSound.play();
                                if (coinsCollectedCount == 10)
                                {
                                    player.setPosition(10000.f, groundY);
                                    velocityY = 0.f;
                                    isOnGround = true;
                                    mariohb.setPosition(player.getPosition());
                                    isVictory = true;
                                    victoryTimer = 0.f;
                                    finalScoreText.setString("Score: " + to_string(score));
                                    FloatRect fsBounds = finalScoreText.getLocalBounds();
                                    finalScoreText.setOrigin(fsBounds.left + fsBounds.width / 2.f, fsBounds.top + fsBounds.height / 2.f);
                                    break;
                                }
                            }
                        }
                    }
                }

                if (!isVictory && mariohb.getGlobalBounds().intersects(goomba.getGlobalBounds()))
                {
                    isDead = true;
                    bg_music.stop();
                    deathSound.play();
                    player.setTexture(death, true);
                    player.setOrigin(death.getSize().x / 2.f, death.getSize().y / 2.f);
                    finalScoreText.setString("Score: " + to_string(score));
                    FloatRect fsBounds = finalScoreText.getLocalBounds();
                    finalScoreText.setOrigin(fsBounds.left + fsBounds.width / 2.f, fsBounds.top + fsBounds.height / 2.f);
                }
                else if (isVictory)
                {
                    player.setTexture(mario);
                    player.setTextureRect(IntRect(2 * frameW, 0, frameW, frameH));
                    player.setOrigin(frameW / 2.f, frameH / 2.f);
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
        }

        window.clear();

        if (gameState == 0 || gameState == 2 || gameState == 3 || gameState == 4)
        {
            float menuCenterX = 683.f;
            bool showFrozenGame = (gameState == 4 || ((gameState == 2 || gameState == 3) && returnState == 4));
            if (showFrozenGame)
            {
                menuCenterX = player.getPosition().x;
                if (menuCenterX < 683.f)
                    menuCenterX = 683.f;
                if (menuCenterX > stageWidth - 683.f)
                    menuCenterX = stageWidth - 683.f;
            }

            camera.setCenter(menuCenterX, 384.f);
            window.setView(camera);
            window.draw(bg);
            window.draw(stage);

            if (showFrozenGame)
            {
                for (int i = 0; i < 10; i++)
                {
                    if (!coinCollected[i])
                        window.draw(coins[i]);
                }
                window.draw(goomba);
                window.draw(player);
                if (isSansVictory)
                    window.draw(sans);
            }

            menuOverlay.setPosition(menuCenterX - 683.f, 0.f);
            window.draw(menuOverlay);

            if (gameState == 0)
            {
                for (int i = 0; i < 4; i++)
                {
                    if (i == menuSelection)
                    {
                        menuItems[i].setCharacterSize(62);
                        menuItems[i].setFillColor(Color::Yellow);
                    }
                    else
                    {
                        menuItems[i].setCharacterSize(48);
                        menuItems[i].setFillColor(Color::White);
                    }
                    FloatRect mBounds = menuItems[i].getLocalBounds();
                    menuItems[i].setOrigin(mBounds.left + mBounds.width / 2.f, mBounds.top + mBounds.height / 2.f);
                    menuItems[i].setPosition(683.f, 240.f + i * 95.f);
                    window.draw(menuItems[i]);
                }
            }
            else if (gameState == 4)
            {
                for (int i = 0; i < 5; i++)
                {
                    if (i == pauseSelection)
                    {
                        pauseItems[i].setCharacterSize(62);
                        pauseItems[i].setFillColor(Color::Yellow);
                    }
                    else
                    {
                        pauseItems[i].setCharacterSize(48);
                        pauseItems[i].setFillColor(Color::White);
                    }
                    FloatRect pBounds = pauseItems[i].getLocalBounds();
                    pauseItems[i].setOrigin(pBounds.left + pBounds.width / 2.f, pBounds.top + pBounds.height / 2.f);
                    pauseItems[i].setPosition(menuCenterX, 214.f + i * 85.f);
                    window.draw(pauseItems[i]);
                }
            }
            else if (gameState == 2)
            {
                optionsText.setPosition(menuCenterX, 320.f);
                backText.setPosition(menuCenterX, 500.f);
                window.draw(optionsText);
                window.draw(backText);
            }
            else if (gameState == 3)
            {
                creditsText.setPosition(menuCenterX, 300.f);
                creditsSubText.setPosition(menuCenterX, 365.f);
                backText.setPosition(menuCenterX, 500.f);
                window.draw(creditsText);
                window.draw(creditsSubText);
                window.draw(backText);
            }
        }
        else if (gameState == 1)
        {
            float camX = player.getPosition().x;
            if (camX < 683.f)
                camX = 683.f;
            if (camX > stageWidth - 683.f)
                camX = stageWidth - 683.f;
            camera.setCenter(camX, 384.f);
            window.setView(camera);

            window.draw(bg);
            window.draw(stage);
            for (int i = 0; i < 10; i++)
            {
                if (!coinCollected[i])
                    window.draw(coins[i]);
            }
            window.draw(goomba);
            window.draw(player);
            if (isSansVictory)
                window.draw(sans);
            if (isGameOver)
            {
                gameOverText.setPosition(camX, 330.f);
                finalScoreText.setPosition(camX, 430.f);
                window.draw(gameOverText);
                window.draw(finalScoreText);
            }
            else if (isVictory)
            {
                victoryText.setPosition(camX, 330.f);
                finalScoreText.setPosition(camX, 430.f);
                window.draw(victoryText);
                window.draw(finalScoreText);
            }
            else if (!isDead)
            {
                scoreText.setString("Score: " + to_string(score));
                scoreText.setPosition(camX - 650.f, 20.f);
                window.draw(scoreText);
            }
        }

        window.display();
    }

    return 0;
}