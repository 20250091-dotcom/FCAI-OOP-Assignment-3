#ifndef GAME_MENU_H
#define GAME_MENU_H

class GameMenu {
public:
    void displayMenu() const;
    void run();

private:
    void playNumerical();
    void playInfinity();
    void playSUS();
    void playFourInARow();
    void playMemory();
    void playFiveByFive();
    void playWord(); 
    void play_misere();
    void playFourByFour();
    void playPyramid();
};

#endif
