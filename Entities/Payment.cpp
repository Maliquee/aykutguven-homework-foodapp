#include "Payment.h"
#include <stdexcept>
using namespace std;

Payment::Payment(double amount) : amount(amount) {
    if (amount <= 0)
        throw invalid_argument("Payment amount must be greater than 0");
}

double Payment::getAmount() const { return amount; }

// Varsayılan: sadece türünü göster. Kart ödemeleri bunu override eder.
string Payment::getDetails() const { return getType(); }

string Payment::toFileString() const { return getType(); }
