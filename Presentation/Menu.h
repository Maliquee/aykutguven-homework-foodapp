#ifndef PDKPROJECT_MENU_H
#define PDKPROJECT_MENU_H

#include <string>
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

public:
    virtual ~Menu() = default;

    void run();
};

#endif //PDKPROJECT_MENU_H
