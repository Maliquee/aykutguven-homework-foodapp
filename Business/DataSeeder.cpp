#include "DataSeeder.h"
using namespace std;

void DataSeeder::seedIfEmpty(AuthService& authService, ShopService& shopService) {
    if (!authService.getAllUsers().empty())
        return;

    authService.registerAdmin("Admin", "admin@pdk.com", "admin123");

    int kebapShop = shopService.createShop("Lezzet Kebap", "Ali Demir", "ali@pdk.com", "1234");
    shopService.addProduct(kebapShop, "Lahmacun", 80, 20);
    shopService.addProduct(kebapShop, "Adana Kebap", 250, 15);
    shopService.addProduct(kebapShop, "Ayran", 20, 50);

    int pizzaShop = shopService.createShop("Pizza Roma", "Ayse Yilmaz", "ayse@pdk.com", "1234");
    shopService.addProduct(pizzaShop, "Margherita", 220, 10);
    shopService.addProduct(pizzaShop, "Pepperoni", 260, 10);
    shopService.addProduct(pizzaShop, "Cola", 35, 30);

    int dessertShop = shopService.createShop("Tatli Evi", "Can Kaya", "can@pdk.com", "1234");
    shopService.addProduct(dessertShop, "Baklava", 150, 25);
    shopService.addProduct(dessertShop, "Sutlac", 70, 20);

    authService.registerCustomer("Mehmet Oz", "mehmet@pdk.com", "1234", "Kadikoy, Istanbul");
    authService.registerCustomer("Zeynep Ak", "zeynep@pdk.com", "1234", "Besiktas, Istanbul");
}
