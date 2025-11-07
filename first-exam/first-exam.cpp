#include <iostream>
#include "hangman.h"
#include "Windows.h"

using namespace std;

int main() {
    char playAgain;
    SetConsoleOutputCP(1251);

    do {
        HangmanGame game;
        game.playGame();

        cout << "\nХочете зіграти ще раз? (y/n): ";
        cin >> playAgain;
        playAgain = tolower(playAgain);

    } while (playAgain == 'y' || playAgain == 'у'); // Inglis y Ucraniano y
    cout << "Дякуємо за гру! До побачення!" << endl;

}
