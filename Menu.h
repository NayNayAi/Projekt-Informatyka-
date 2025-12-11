#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>

#define Pozycje_W_Menu 4  

class Menu
{
private:
    sf::Font font;
    sf::Text menu[Pozycje_W_Menu];
    int wybranaPozycja = 0;

public:
    Menu(float width, float height);
    ~Menu() {}

    void menu_up();
    void menu_down();
    int getWybrane() const { return wybranaPozycja; }

    void draw(sf::RenderWindow &window);
};
