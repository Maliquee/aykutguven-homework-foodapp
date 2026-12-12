#include "CardPayment.h"
#include <cctype>
#include <ctime>
using namespace std;

CardPayment::CardPayment(double amount, const string& cardNumber, const string& expiry)
    : Payment(amount), cardNumber(normalizeCardNumber(cardNumber)), expiry(normalizeExpiry(expiry)) {}

string CardPayment::normalizeCardNumber(const string& input) {
    string result;
    for (char c : input) {
        if (c != ' ')
            result += c;
    }
    return result;
}

string CardPayment::normalizeExpiry(const string& input) {
    // Eğik çizgisiz 4 rakam yazıldıysa araya '/' eklenir
    if (input.length() == 4) {
        for (char c : input) {
            if (!isdigit(static_cast<unsigned char>(c)))
                return input;
        }
        return input.substr(0, 2) + "/" + input.substr(2);
    }
    return input;
}

// Kart numarası tam 16 rakam olmalı
string CardPayment::validateCardNumber(const string& cardNumber) {
    if (cardNumber.length() != 16)
        return "Card number must be exactly 16 digits.";
    for (char c : cardNumber) {
        if (!isdigit(static_cast<unsigned char>(c)))
            return "Card number must be exactly 16 digits.";
    }
    return "";
}

// Son kullanma tarihi "MM/YY" biçiminde, ay 01-12 arası ve geçmemiş olmalı
string CardPayment::validateExpiry(const string& expiry) {
    if (expiry.length() != 5 || expiry[2] != '/' ||
        !isdigit(static_cast<unsigned char>(expiry[0])) || !isdigit(static_cast<unsigned char>(expiry[1])) ||
        !isdigit(static_cast<unsigned char>(expiry[3])) || !isdigit(static_cast<unsigned char>(expiry[4])))
        return "Expiry date must be in MM/YY format (e.g. 12/28).";

    int month = (expiry[0] - '0') * 10 + (expiry[1] - '0');
    if (month < 1 || month > 12)
        return "Month must be between 01 and 12.";

    // Kart, son kullanma ayının sonuna kadar geçerlidir ("12/26" -> Aralık 2026 sonuna kadar)
    int year = 2000 + (expiry[3] - '0') * 10 + (expiry[4] - '0');
    time_t now = time(nullptr);
    tm* today = localtime(&now);
    int currentYear = today->tm_year + 1900;   // tm_year 1900'den itibaren sayar
    int currentMonth = today->tm_mon + 1;      // tm_mon 0-11 arası
    if (year < currentYear || (year == currentYear && month < currentMonth))
        return "This card has expired.";
    return "";
}

bool CardPayment::isCardValid() const {
    return validateCardNumber(cardNumber).empty() && validateExpiry(expiry).empty();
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
