#pragma once
#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <ctime>
#include <fstream>
#include <random>

using namespace std;

class HangmanGame {
private:
    string secretWord;          //zagadane slovo
    string currentProgress;     //vidgaduvana
    vector<char> usedLetters;   //bukvi ispolzovani
    int attemptsLeft;           //ostavshiesa sprobi
    int maxAttempts;            //max sprob
    time_t startTime;           //time game

    //deshofruvana
    string decryptWord(const string& encrypted);//chatgpt

    //beremo slova z fail
    vector<string> loadWordsFromFile(const string& filename);

    //random slovo
    string chooseRandomWord();

    //zanovo progres 
    void updateProgress(char letter);

    //zoconchit
    bool isGameOver() const;

    //game WIN
    bool isGameWon() const;

public:
    HangmanGame();

    void playGame();

    //displei
    void displayHangman() const;

    //statik
    void displayStatistics() const;
};