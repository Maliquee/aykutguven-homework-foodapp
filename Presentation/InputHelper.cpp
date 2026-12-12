#include "InputHelper.h"
#include <cstdlib>
#include <iostream>
#include <limits>
using namespace std;

// Giriş akışı kapandıysa (Ctrl+D) sonsuz döngüye girmemek için programdan çık
void InputHelper::exitIfInputClosed() {
    if (cin.eof()) {
        cout << "\nInput closed. Goodbye!\n";
        exit(0);
    }
}

int InputHelper::readInt(const string& prompt, int min, int max) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        exitIfInputClosed();
        if (cin.fail()) {
            cin.clear();   // hata durumunu temizle
            cin.ignore(numeric_limits<streamsize>::max(), '\n');   // hatalı satırı at
            cout << "Please enter a number.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (value < min || value > max) {
            if (min == max)
                cout << "Please enter " << min << ".\n";   // tek seçenek varsa (ör. yalnızca "0. Back")
            else
                cout << "Please enter a number between " << min << " and " << max << ".\n";
            continue;
        }
        return value;
    }
}

double InputHelper::readDouble(const string& prompt, double min) {
    double value;
    while (true) {
        cout << prompt;
        cin >> value;
        exitIfInputClosed();
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a number.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (value < min) {
            cout << "Value must be at least " << min << ".\n";
            continue;
        }
        return value;
    }
}

string InputHelper::readString(const string& prompt) {
    string value;
    while (true) {
        cout << prompt;
        getline(cin, value);
        exitIfInputClosed();
        if (value.empty()) {
            cout << "This field cannot be empty.\n";
            continue;
        }
        if (value.find('|') != string::npos) {   // '|' dosyada ayırıcı olarak kullanılıyor
            cout << "The '|' character is not allowed.\n";
            continue;
        }
        return value;
    }
}

bool InputHelper::readYesNo(const string& prompt) {
    while (true) {
        string answer = readString(prompt + " (y/n): ");
        if (answer == "y" || answer == "Y")
            return true;
        if (answer == "n" || answer == "N")
            return false;
        cout << "Please enter y or n.\n";
    }
}
