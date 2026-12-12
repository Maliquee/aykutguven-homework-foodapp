#include <exception>
#include <iomanip>
#include <iostream>
#include "AuthService.h"
#include "CartService.h"
#include "DataSeeder.h"
#include "MainMenu.h"
#include "OrderRepository.h"
#include "OrderService.h"
#include "RatingService.h"
#include "ShopRepository.h"
#include "ShopService.h"
#include "UserRepository.h"
using namespace std;

int main() {
    cout << fixed << setprecision(2);   // fiyatlar 2 basamakla gösterilsin

    try {
        // 1) DataAccess: veriler .txt dosyalarından okunur
        UserRepository userRepository("users.txt");
        ShopRepository shopRepository("shops.txt");
        OrderRepository orderRepository("orders.txt");
        userRepository.loadFromFile();
        shopRepository.loadFromFile();
        orderRepository.loadFromFile();

        // 2) Business: servisler repository'lere bağlanır
        AuthService authService(userRepository);
        OrderService orderService(orderRepository, shopRepository);
        ShopService shopService(shopRepository, authService, orderService);
        CartService cartService(shopRepository);
        RatingService ratingService(orderRepository, shopRepository);

        // İlk çalıştırmada örnek veri
        DataSeeder::seedIfEmpty(authService, shopService);

        // 3) Presentation: uygulama başlar
        MainMenu mainMenu(authService, shopService, cartService, orderService, ratingService);
        mainMenu.run();
        cout << "Goodbye!\n";
    } catch (const exception& e) {
        cout << "Unexpected error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
