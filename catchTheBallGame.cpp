#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

int main()
{
    srand(time(0));

    bool gameOver = false;
    bool paused = false;
    bool restartRequested = false;
    int score = 0;
    int highScore = 0;


    std::vector<sf::CircleShape> cs;

    sf::RenderWindow window(sf::VideoMode(800, 600), "SFML Cember Tasiyici");
    window.setFramerateLimit(60);

    sf::CircleShape circle(50.f);
    circle.setFillColor(sf::Color::Yellow);
    circle.setPosition(200.f, 500.f);

    sf::CircleShape hedef(25.f);
    hedef.setFillColor(sf::Color::Cyan);

    hedef.setPosition(250.f, -10.f);
    cs.push_back(hedef);
    hedef.setPosition(100.f, -50.f);
    cs.push_back(hedef);
    hedef.setPosition(500.f, -105.f);
    cs.push_back(hedef);

    float moveSpeed = 10.f;
    bool carpisma = false;

    sf::Font font;
    if (!font.loadFromFile("ARIAL.ttf"))
    {
        std::cerr << "Font yuklenemedi!" << std::endl;
        return -1;
    }

    sf::SoundBuffer yeniSkorSes;
    if (!yeniSkorSes.loadFromFile("getCoin2.wav")) {
        std::cerr << "Ses dosyasi yuklenemedi!" << std::endl;
        return -1;
    }
    sf::Sound pointSoundWin;
    pointSoundWin.setBuffer(yeniSkorSes);

    sf::SoundBuffer skorKaybetSes;
    if (!skorKaybetSes.loadFromFile("loseSkor2.wav")) {
        std::cerr << "Ses dosyasi yuklenemedi!" << std::endl;
        return -1;
    }
    sf::Sound pointSoundLose;
    pointSoundLose.setBuffer(skorKaybetSes);

    sf::SoundBuffer gameOverSes;
    if (!gameOverSes.loadFromFile("gameOverMusic2.ogg")) {
        std::cerr << "Game Over ses dosyasi yuklenemedi!" << std::endl;
        return -1;
    }
    sf::Sound gameOverSound;
    gameOverSound.setBuffer(gameOverSes);

    sf::Music backmusic;
    if (!backmusic.openFromFile("loopBackMusic2.ogg"))
    {
        std::cerr << "background.ogg dosyasi yuklenemedi!" << std::endl;
        return -1;
    }
    backmusic.setLoop(true);
    bool isMusicPlaying = false;

    sf::Text text;
    text.setFont(font);
    text.setCharacterSize(20);
    text.setFillColor(sf::Color::Red);
    text.setStyle(sf::Text::Bold);
    text.setPosition(10.f, 10.f);

    sf::Text gameOverText;
    gameOverText.setFont(font);
    gameOverText.setCharacterSize(30);
    gameOverText.setFillColor(sf::Color::Red);
    gameOverText.setStyle(sf::Text::Bold);
    gameOverText.setPosition(120.f, 250.f);
    gameOverText.setString("");

    sf::Text pauseText;
    pauseText.setFont(font);
    pauseText.setCharacterSize(30);
    pauseText.setFillColor(sf::Color::White);
    pauseText.setStyle(sf::Text::Bold);
    pauseText.setPosition(290.f, 280.f);
    pauseText.setString("DURAKLATILDI");


    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::KeyPressed)
            {
                if (event.key.code == sf::Keyboard::M)
                {
                    if (isMusicPlaying)
                    {
                        backmusic.stop();
                        isMusicPlaying = false;
                        cout << "Muzik durduruldu." << endl;
                    }
                    else
                    {
                        backmusic.play();
                        isMusicPlaying = true;
                        cout << "Muzik baslatildi." << endl;
                    }
                }

                if (event.key.code == sf::Keyboard::P)
                {
                    paused = !paused;
                    cout << (paused ? "Oyun duraklatildi." : "Oyun devam ediyor.") << endl;
                }

                if (event.key.code == sf::Keyboard::R)
                {
                    restartRequested = true;
                }
            }
        }

        // RESTART
        if (restartRequested)
        {
            score = 0;
            gameOver = false;
            paused = false;
            gameOverText.setString("");
            circle.setPosition(200.f, 500.f);

            for (int i = 0; i < cs.size(); i++)
            {
                int randomX = rand() % 600;
                cs[i].setPosition(randomX, -50.f * (i + 1));
            }

            if (!isMusicPlaying)
            {
                backmusic.play();
                isMusicPlaying = true;
            }

            restartRequested = false;
            cout << "Oyun yeniden basladi." << endl;
        }

        // GÜNCELLEME
        if (!gameOver && !paused)
        {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
                circle.move(-moveSpeed, 0.f);
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
                circle.move(moveSpeed, 0.f);

            for (int i = 0; i < cs.size(); i++)
                cs[i].move(0.f, 4.0f);

            for (int i = 0; i < cs.size(); i++)
            {
                carpisma = circle.getGlobalBounds().intersects(cs[i].getGlobalBounds());

                if (carpisma)
                {
                    int randomNum = rand() % 600;
                    cs[i].setPosition(randomNum, 0.f);
                    score += 10;
                    if (score > highScore)
                        highScore = score;
                    pointSoundWin.play();
                }

                sf::Vector2f pos = cs[i].getPosition();
                if (pos.y > 800)
                {
                    int randomNum = rand() % 600;
                    cs[i].setPosition(randomNum, 0.f);
                    score -= 10;
                    pointSoundLose.play();

                    if (!gameOver)
                    {
                        gameOver = true;
                        gameOverSound.play();
                        backmusic.stop();
                        isMusicPlaying = false;
                        gameOverText.setString("Oyunu Kaybettin! En Yüksek Skor: " + to_string(highScore));
                    }
                }
            }
        }

        // ÇÝZÝM
        window.clear(sf::Color::Black);
        text.setString("Skor: " + to_string(score));
        window.draw(text);
        window.draw(circle);

        for (int i = 0; i < cs.size(); i++)
            window.draw(cs[i]);

        if (gameOver)
            window.draw(gameOverText);

        if (paused && !gameOver)
            window.draw(pauseText);

        window.display();
    }

    return 0;
}
