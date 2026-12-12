#ifndef PDKPROJECT_MENU_H
#define PDKPROJECT_MENU_H

#include <string>
#include <vector>
#include "Order.h"

// SOYUTLAMA: Tüm menülerin ortak iskeleti. run() döngüsü burada bir kez yazılır;
// başlık, seçenekler ve seçimin ne yapacağı alt sınıflarda belirlenir (ÇOK BİÇİMLİLİK).
class Menu {
protected:
    virtual std::string getTitle() const = 0;
    virtual void printOptions() const = 0;
    virtual int getOptionCount() const = 0;      // 0 her zaman çıkış
    virtual void handleChoice(int choice) = 0;

    static void printOrder(const Order& order);  // sipariş ayrıntısını yazdırır
    // "Rateable orders: #3, #5" gibi kısa numara listesi
    static void printOrderIds(const std::string& label, const std::vector<const Order*>& orders);

public:
    virtual ~Menu() = default;

    void run();
};

#endif //PDKPROJECT_MENU_H
