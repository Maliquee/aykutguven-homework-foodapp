#ifndef PDKPROJECT_CASHONDELIVERY_H
#define PDKPROJECT_CASHONDELIVERY_H

#include "Payment.h"

// KALITIM: Kapıda ödeme, Payment'tan türer.
class CashOnDelivery : public Payment {
public:
    explicit CashOnDelivery(double amount);

    bool pay() override;
    std::string getType() const override;
};

#endif //PDKPROJECT_CASHONDELIVERY_H
