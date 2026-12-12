#include "CardPayment.h"
#include <cctype>
using namespace std;

CardPayment::CardPayment(double amount, const string& cardNumber, const string& expiry)
    : Payment(amount), cardNumber(cardNumber), expiry(expiry) {}

// Kart numarası 16 rakam, son kullanma tarihi "MM/YY" biçiminde olmalı
bool CardPayment::isCardValid() const {
    if (cardNumber.length() != 16)
        return false;
    for (char c : cardNumber) {
        if (!isdigit(static_cast<unsigned char>(c)))
            return false;
    }

    if (expiry.length() != 5 || expiry[2] != '/')
        return false;
    if (!isdigit(static_cast<unsigned char>(expiry[0])) || !isdigit(static_cast<unsigned char>(expiry[1])) ||
        !isdigit(static_cast<unsigned char>(expiry[3])) || !isdigit(static_cast<unsigned char>(expiry[4])))
        return false;

    int month = (expiry[0] - '0') * 10 + (expiry[1] - '0');
    return month >= 1 && month <= 12;
}

// Güvenlik için yalnızca son 4 hane gösterilir ve dosyaya kaydedilir
string CardPayment::getMaskedNumber() const {
    if (cardNumber.length() < 4)
        return "****";
    return "**** " + cardNumber.substr(cardNumber.length() - 4);
}

string CardPayment::getExpiry() const { return expiry; }

bool CardPayment::pay() { return isCardValid(); }

string CardPayment::getDetails() const {
    return getType() + " (" + getMaskedNumber() + ")";
}

string CardPayment::toFileString() const {
    string lastFour = cardNumber.length() < 4 ? cardNumber : cardNumber.substr(cardNumber.length() - 4);
    return getType() + "|" + lastFour + "|" + expiry;
}
