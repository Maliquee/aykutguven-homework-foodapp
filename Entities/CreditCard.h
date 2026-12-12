#ifndef PDKPROJECT_CREDITCARD_H
#define PDKPROJECT_CREDITCARD_H

#include "CardPayment.h"

// KALITIM: CreditCard -> CardPayment -> Payment (çok seviyeli kalıtım)
class CreditCard : public CardPayment {
private:
    int installments;   // taksit sayısı (1 = tek çekim)

public:
    CreditCard(double amount, const std::string& cardNumber, const std::string& expiry, int installments = 1);

    int getInstallments() const;

    bool pay() override;
    std::string getType() const override;
    std::string getDetails() const override;
    std::string toFileString() const override;
};

#endif //PDKPROJECT_CREDITCARD_H
