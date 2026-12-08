#ifndef GAME_MENU_H
#define GAME_MENU_H

class GameMenu {
    public:
    void displayMenu() const;
    void run();

    private:
    void playNumerical();
    void playInfinity();
};

#endif