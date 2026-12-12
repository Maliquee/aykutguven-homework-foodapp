#ifndef PDKPROJECT_DEBITCARD_H
#define PDKPROJECT_DEBITCARD_H

#include "CardPayment.h"

// KALITIM: Banka kartı. Taksit yok; kart kontrolü CardPayment'tan gelir.
class DebitCard : public CardPayment {
public:
    DebitCard(double amount, const std::string& cardNumber, const std::string& expiry);

    std::string getType() const override;
};

#endif //PDKPROJECT_DEBITCARD_H
