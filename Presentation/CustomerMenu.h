#ifndef PDKPROJECT_CUSTOMERMENU_H
#define PDKPROJECT_CUSTOMERMENU_H

#include <memory>
#include "Cart.h"
#include "CartService.h"
#include "Menu.h"
#include "OrderService.h"
#include "RatingService.h"
#include "ShopService.h"

// KALITIM: Menu'den türer, kendi seçeneklerini tanımlar
class CustomerMenu : public Menu {
private:
    int customerId;
    std::string customerName;
    Cart cart;   // sepet oturum boyunca bellekte tutulur
    ShopService& shopService;
    CartService& cartService;
    OrderService& orderService;
    RatingService& ratingService;

    bool listShops() const;   // mağaza yoksa false
    void browseShop();
    void manageCart();
    int askCartProductId();   // sepetteki bir ürünün ID'si girilene kadar sorar, 0 = geri
    void printCart() const;
    bool placeOrder();   // sipariş verildiyse true, ödemeden vazgeçildiyse false
    std::unique_ptr<Payment> choosePayment(double amount);   // vazgeçilirse nullptr
    // Geçerli değer girilene kadar sorar; "0" girilirse boş string döner (vazgeç)
    std::string askCardNumber();
    std::string askExpiry();
    void printCustomerOrder(const Order& order) const;
    void showMyOrders();   // siparişler + alt menü (puan verme)
    void rateOrder(const std::vector<const Order*>& rateableOrders);

protected:
    std::string getTitle() const override;
    void printOptions() const override;
    int getOptionCount() const override;
    void handleChoice(int choice) override;

public:
    CustomerMenu(int customerId, const std::string& customerName, ShopService& shopService,
                 CartService& cartService, OrderService& orderService, RatingService& ratingService);
};

#endif //PDKPROJECT_CUSTOMERMENU_H
