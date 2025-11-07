#include "hangman.h"
#include "Windows.h"

// Простий алгоритм дешифрування (зсув на 1 позицію назад в ASCII)
string HangmanGame::decryptWord(const string& encrypted) {//chat gpt
    string decrypted = encrypted;
    for (char& c : decrypted) {
        c = c - 1; // Зсув ASCII коду на 1 назад
    }
    return decrypted;
}

vector<string> HangmanGame::loadWordsFromFile(const string& filename) {
    vector<string> words;
    ifstream file(filename);

    if (!file.is_open()) {
        vector<string> backupWords = {//y mena problimi s failami
            "dpnf"// come ball deer club ear  fort good   , "bttf", "cffl", "dpmb", "fbs", "gpsu", "hppe"
        };
        for (auto& word : backupWords) {
            words.push_back(decryptWord(word));
        }
        return words;
    }

    string encryptedWord;
    while (getline(file, encryptedWord)) {
        if (!encryptedWord.empty()) {
            words.push_back(decryptWord(encryptedWord));
        }
    }
    file.close();

    //fail porognii
    if (words.empty()) {
        vector<string> backupWords = {
            "dpnf"
        };
        for (auto& word : backupWords) {
            words.push_back(decryptWord(word));
        }
    }
    return words;
}

//random world
string HangmanGame::chooseRandomWord() {
    vector<string> words = loadWordsFromFile("words.txt");

    //random world de fail
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(0, words.size() - 1);

    return words[dis(gen)];
}

//onovlena posle sprobi
void HangmanGame::updateProgress(char letter) {
    bool found = false;
    for (size_t i = 0; i < secretWord.length(); i++) {
        if (tolower(secretWord[i]) == tolower(letter)) {
            currentProgress[i] = secretWord[i];
            found = true;
        }
    }

    if (!found) {
        attemptsLeft--;
    }
}


bool HangmanGame::isGameOver() const {
    return attemptsLeft <= 0 || isGameWon();
}


bool HangmanGame::isGameWon() const {
    return currentProgress == secretWord;
}

//konstructor
HangmanGame::HangmanGame() {
    secretWord = chooseRandomWord();
    currentProgress = string(secretWord.length(), '_');
    attemptsLeft = 6; //!!
    maxAttempts = 6;
    startTime = time(nullptr);
}

//vidomragena
void HangmanGame::displayHangman() const {
    cout << "\nШИБЕНИЦЯ" << endl;
    cout << "Спроб залишилось: " << attemptsLeft << "/" << maxAttempts << endl;
    cout << endl;

    //progres
    cout << "Слово: ";
    for (char c : currentProgress) {
        cout << c << " ";
    }
    cout << endl;

    //ispolzovanoe bukvi 
    if (!usedLetters.empty()) {
        cout << "Використані літери: ";
        for (char c : usedLetters) {
            cout << c << " ";
        }
        cout << endl;
    }

    //kartinki 
    switch (attemptsLeft) {
    case 6:
        cout << "  ____" << endl;
        cout << " |    |" << endl;
        cout << " |" << endl;
        cout << " |" << endl;
        cout << " |" << endl;
        cout << "=|=" << endl;
        break;
    case 5:
        cout << "  ____" << endl;
        cout << " |    |" << endl;
        cout << " |    O" << endl;
        cout << " |" << endl;
        cout << " |" << endl;
        cout << "=|=" << endl;
        break;
    case 4:
        cout << "  ____" << endl;
        cout << " |    |" << endl;
        cout << " |    O" << endl;
        cout << " |    |" << endl;
        cout << " |" << endl;
        cout << "=|=" << endl;
        break;
    case 3:
        cout << "  ____" << endl;
        cout << " |    |" << endl;
        cout << " |    O" << endl;
        cout << " |   /|" << endl;
        cout << " |" << endl;
        cout << "=|=" << endl;
        break;
    case 2:
        cout << "  ____" << endl;
        cout << " |    |" << endl;
        cout << " |    O" << endl;
        cout << " |   /|\\" << endl;
        cout << " |" << endl;
        cout << "=|=" << endl;
        break;
    case 1:
        cout << "  ____" << endl;
        cout << " |    |" << endl;
        cout << " |    O" << endl;
        cout << " |   /|\\" << endl;
        cout << " |   /" << endl;
        cout << "=|=" << endl;
        break;
    case 0:
        cout << "  ____" << endl;
        cout << " |    |" << endl;
        cout << " |    O" << endl;
        cout << " |   /|\\" << endl;
        cout << " |   / \\" << endl;
        cout << "=|=" << endl;
        break;
    }
    cout << endl;
}

//statistika
void HangmanGame::displayStatistics() const {
    time_t endTime = time(nullptr);
    double gameTime = difftime(endTime, startTime);

    cout << "Час гри: " << gameTime << " секунд" << endl;
    cout << "Кількість спроб: " << (maxAttempts - attemptsLeft) << endl;
    cout << "Шукане слово: " << secretWord << endl;
    cout << "Використані літери: ";

    if (usedLetters.empty()) {
        cout << "немає";
    }
    else {
        for (char c : usedLetters) {
            cout << c << " ";
        }
    }
    cout << endl;

    if (isGameWon()) {
        cout << "Результат: ВИ ПЕРЕМОГЛИ " << endl;
    }
    else {
        cout << "Результат: ГРА ЗАКІНЧЕНА " << endl;
    }
}

// metodi
void HangmanGame::playGame() {
    cout << "Ласкаво просимо в гру 'Шибениця'!" << endl;
    cout << "Спробуйте відгадати слово по літерах." << endl;
    cout << "У вас є " << maxAttempts << " спроб." << endl;

    while (!isGameOver()) {
        displayHangman();

        char guess;
        cout << "Введіть літеру: ";
        cin >> guess;
        guess = tolower(guess);

        //pravelnu bukvy
        if (!isalpha(guess)) {
            cout << "Будь ласка, введіть коректну літеру!" << endl;
            continue;
        }

        //bukva ispolzovana
        if (find(usedLetters.begin(), usedLetters.end(), guess) != usedLetters.end()) {
            cout << "Ви вже використовували цю літеру!" << endl;
            continue;
        }

        //ispolzovani bukvi
        usedLetters.push_back(guess);

        //progres
        updateProgress(guess);

        // proverka
        if (secretWord.find(guess) != string::npos) {
            cout << "Вітаємо! Літера '" << guess << "' є в слові!" << endl;
        }
        else {
            cout << "На жаль, літери '" << guess << "' немає в слові." << endl;
        }
    }

    displayHangman();
    displayStatistics();
}