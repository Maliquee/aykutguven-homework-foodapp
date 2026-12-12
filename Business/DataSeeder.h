#ifndef PDKPROJECT_DATASEEDER_H
#define PDKPROJECT_DATASEEDER_H

#include "AuthService.h"
#include "ShopService.h"

// İlk çalıştırmada (hiç kullanıcı yoksa) örnek veri oluşturur
class DataSeeder {
public:
    static void seedIfEmpty(AuthService& authService, ShopService& shopService);
};

#endif //PDKPROJECT_DATASEEDER_H
