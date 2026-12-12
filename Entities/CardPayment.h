#ifndef PDKPROJECT_CARDPAYMENT_H
#define PDKPROJECT_CARDPAYMENT_H

#include "Payment.h"

// KALITIM + SOYUTLAMA: Kart ödemelerinin ortak kısmı. getType() yazılmadığı için
// bu sınıf da soyuttur; CreditCard ve DebitCard bundan türer.
class CardPayment : public Payment {
private:
    std::string cardNumber;
    std::string expiry;      // "MM/YY"

protected:
    bool isCardValid() const;   // alt sınıflar kullanabilsin diye protected

public:
    CardPayment(double amount, const std::string& cardNumber, const std::string& expiry);

    std::string getMaskedNumber() const;   // "**** 1234"
    std::string getExpiry() const;

    bool pay() override;
    std::string getDetails() const override;
    std::string toFileString() const override;
};

#endif //PDKPROJECT_CARDPAYMENT_H
