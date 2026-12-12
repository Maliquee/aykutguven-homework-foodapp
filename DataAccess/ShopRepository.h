#ifndef PDKPROJECT_SHOPREPOSITORY_H
#define PDKPROJECT_SHOPREPOSITORY_H

#include <string>
#include <vector>
#include "IRepository.h"
#include "Shop.h"

// Dosya biçimi:
//   N|sıradakiMağazaId                      (ilk satır)
//   S|id|ad|ownerId|toplamPuan|puanSayısı|sıradakiÜrünId   (mağaza)
//   P|id|ad|fiyat|stok                     (mağazanın ürünleri, mağaza satırının altında)
class ShopRepository : public IRepository<Shop> {
private:
    std::vector<Shop> shops;
    std::string fileName;
    int nextId;   // silinen mağazaların ID'si tekrar kullanılmasın diye dosyada saklanır

public:
    explicit ShopRepository(const std::string& fileName);

    void add(const Shop& shop);
    Shop* findById(int id) override;
    bool remove(int id) override;
    const std::vector<Shop>& getAll() const;
    int getNextId() const;

    void loadFromFile() override;
    void saveToFile() const override;
};

#endif //PDKPROJECT_SHOPREPOSITORY_H
