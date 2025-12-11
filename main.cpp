#include <SFML/Graphics.hpp>
#include <iostream>

#include "Menu.h"
#include "Game.h"
#include "gamestate.h"


enum class Tryb
{
    Menu,
    Granie,
    Pauza,
    Przegrana,
    Exiting
};

int main()
{
    sf::RenderWindow window(sf::VideoMode(800, 640), "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(window.getSize().x, window.getSize().y);
    Gra gra;
    StanGry szyb_zapis;

    Tryb state = Tryb::Menu;
    sf::Clock clock;

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::KeyPressed)
            {
                if (state == Tryb::Menu)
                {
                    if (event.key.code == sf::Keyboard::Up)
                        menu.menu_up();
                    else if (event.key.code == sf::Keyboard::Down)
                        menu.menu_down();
                    else if (event.key.code == sf::Keyboard::Enter)
                    {
                        int sel = menu.getWybrane();

                        if (sel == 0)
                        {
                            gra = Gra();
                            state = Tryb::Granie;
                        }
                        else if (sel == 1)
                        {
                            StanGry loaded;
                            if (loaded.odczyt_plik("zapis.txt"))
                            {
                                gra.wczytaj(loaded);
                                std::cout << "Wczytano gre!\n";
                                state = Tryb::Granie;
                            }
                            else
                            {
                                std::cout << "Blad: brak pliku zapis.txt\n";
                            }
                        }

                        else if (sel == 2) 
                            window.close();
                    }
                }


                else if (state == Tryb::Granie)
                {
                    if (event.key.code == sf::Keyboard::Left)
                        gra.getPaletka().paletka_lewo();
                    else if (event.key.code == sf::Keyboard::Right)
                        gra.getPaletka().paletka_prawo();

                    gra.getPaletka().ClampToBounds(800.f);


                    if (event.key.code == sf::Keyboard::P)
                    {
                        szyb_zapis.capture(gra.getPaletka(),
                                         gra.getPilka(),
                                         gra.getBloki());
                        gra.getPilka().stop();
                        state = Tryb::Pauza;
                    }


                    if (event.key.code == sf::Keyboard::W)
                        gra.wczytaj(szyb_zapis);


                    if (event.key.code == sf::Keyboard::F5)
                    {
                        StanGry save;
                        save.capture(gra.getPaletka(), gra.getPilka(), gra.getBloki());

                        if (save.ZapisDoPliku("zapis.txt"))
                            std::cout << "Zapisano!\n";
                        else
                            std::cout << "Nie udalo sie zapisac!\n";
                    }
                }


                else if (state == Tryb::Pauza)
                {
                    if (event.key.code == sf::Keyboard::P)
                    {
                        auto v = szyb_zapis.getBallVel();
                        gra.getPilka().setVelocity(v.x, v.y);
                        state = Tryb::Granie;
                    }

                    if (event.key.code == sf::Keyboard::Z)
                        gra.wczytaj(szyb_zapis);

                    if (event.key.code == sf::Keyboard::Escape)
                        state = Tryb::Menu;
                }

                else if (state == Tryb::Przegrana)
                {
                    if (event.key.code == sf::Keyboard::Num1)
                    {
                        gra = Gra();
                        state = Tryb::Granie;
                    }
                    else if (event.key.code == sf::Keyboard::Num2)
                    {
                        state = Tryb::Menu;
                    }
                    else if (event.key.code == sf::Keyboard::Num3)
                    {
                        window.close();
                    }
                }
            }
        }
        //pomiar czasu
        sf::Time dt = clock.restart();
        //czyszczenie klatek
        window.clear();


        if (state == Tryb::Menu)
        {
            menu.draw(window);
        }
        else if (state == Tryb::Granie)
        {
            window.clear(sf::Color(13, 74, 63));
            //pruba aktualizacji
            try
            {
                gra.update(dt);
            }
            catch(...)
            {
                state = Tryb::Przegrana;
            }

            gra.render(window);
        }
        else if (state == Tryb::Pauza)
        {
            gra.render(window);

            sf::Font font;
            font.loadFromFile("arial.ttf");
            sf::Text pauza1("Pauza", font, 24);
            sf::Text pauza2("P=Wznow", font, 24);
            sf::Text pauza3("W=Szybki Zapis", font, 24);
            sf::Text pauza4("F5=Staly Zapis", font, 24);
            pauza1.setFillColor(sf::Color::Yellow);
            pauza2.setFillColor(sf::Color::Green);
            pauza3.setFillColor(sf::Color::Green);
            pauza4.setFillColor(sf::Color::Green);
            pauza1.setPosition(120, 300);
            pauza2.setPosition(120, 340);
            pauza3.setPosition(120, 380);
            pauza4.setPosition(120, 420);
            window.draw(pauza1);
            window.draw(pauza2);
            window.draw(pauza3);
            window.draw(pauza4);
        }
        else if (state == Tryb::Przegrana)
        {
            sf::Font font;
            font.loadFromFile("arial.ttf");

            sf::Text t("Porazka!!", font, 60);
            t.setFillColor(sf::Color::Red);
            t.setPosition(180, 200);

            sf::Text opcja_1("1. Nowa gra", font, 32);
            opcja_1.setPosition(220, 340);

            sf::Text opcja_2("2. Wroc do menu", font, 32);
            opcja_2.setPosition(220, 390);

            sf::Text opcja_3("3. Wyjscie", font, 32);
            opcja_3.setPosition(220, 440);

            window.clear(sf::Color(13, 74, 63));
            window.draw(t);
            window.draw(opcja_1);
            window.draw(opcja_2);
            window.draw(opcja_3);
        }

        window.display();
    }

    return 0;
}
