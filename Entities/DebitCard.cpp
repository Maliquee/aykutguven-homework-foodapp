#include "DebitCard.h"
using namespace std;

DebitCard::DebitCard(double amount, const string& cardNumber, const string& expiry)
    : CardPayment(amount, cardNumber, expiry) {}

string DebitCard::getType() const { return "Debit Card"; }
