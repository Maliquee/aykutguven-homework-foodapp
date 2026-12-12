#include "CreditCard.h"
using namespace std;

CreditCard::CreditCard(double amount, const string& cardNumber, const string& expiry, int installments)
    : CardPayment(amount, cardNumber, expiry), installments(installments) {}

int CreditCard::getInstallments() const { return installments; }

// Üst sınıfın kart kontrolünü kullanır, üstüne taksit kontrolü ekler
bool CreditCard::pay() {
    return CardPayment::pay() && installments >= 1 && installments <= 12;
}

string CreditCard::getType() const { return "Credit Card"; }

string CreditCard::getDetails() const {
    string details = CardPayment::getDetails();
    if (installments > 1)
        details += ", " + to_string(installments) + " installments";
    return details;
}

string CreditCard::toFileString() const {
    return CardPayment::toFileString() + "|" + to_string(installments);
}
