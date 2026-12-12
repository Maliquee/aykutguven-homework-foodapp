#ifndef PDKPROJECT_ORDERREPOSITORY_H
#define PDKPROJECT_ORDERREPOSITORY_H

#include <memory>
#include <string>
#include <vector>
#include "IRepository.h"
#include "Order.h"

// Dosya biçimi:
//   O|id|customerId|shopId|durum|puanlandı|ürünSayısı|ödeme bilgisi...
//   I|productId|ad|birimFiyat|adet          (ürünSayısı kadar satır)
class OrderRepository : public IRepository<Order> {
private:
    std::vector<Order> orders;
    std::string fileName;

    // Dosyadaki ödeme bilgisinden doğru Payment alt sınıfını oluşturur
    static std::unique_ptr<Payment> createPayment(const std::vector<std::string>& parts, double amount);

public:
    explicit OrderRepository(const std::string& fileName);

    void add(Order order);
    Order* findById(int id) override;
    bool remove(int id) override;
    const std::vector<Order>& getAll() const;
    std::vector<Order>& getAll();   // siparişleri değiştirmek gereken servisler için

    void loadFromFile() override;
    void saveToFile() const override;
};

#endif //PDKPROJECT_ORDERREPOSITORY_H
