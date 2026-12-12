#ifndef PDKPROJECT_PAYMENT_H
#define PDKPROJECT_PAYMENT_H

#include <string>

// SOYUTLAMA: Payment soyut bir sınıftır, doğrudan nesnesi oluşturulamaz.
// Her ödeme türü pay() ve getType() fonksiyonlarını kendi şekliyle yazar (ÇOK BİÇİMLİLİK).
class Payment {
private:
    double amount;

public:
    explicit Payment(double amount);
    virtual ~Payment() = default;   // alt sınıflar pointer üzerinden doğru silinsin diye sanal

    double getAmount() const;

    virtual bool pay() = 0;                      // ödeme başarılı mı?
    virtual std::string getType() const = 0;     // "Cash on Delivery", "Credit Card"...
    virtual std::string getDetails() const;      // ekranda gösterilecek bilgi
    virtual std::string toFileString() const;    // dosyaya kaydedilecek bilgi ('|' ile ayrılmış)
};

#endif //PDKPROJECT_PAYMENT_H
