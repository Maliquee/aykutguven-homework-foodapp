#include "ShopService.h"
#include <stdexcept>
using namespace std;

ShopService::ShopService(ShopRepository& shopRepository, AuthService& authService, OrderService& orderService)
    : shopRepository(shopRepository), authService(authService), orderService(orderService) {}

Shop& ShopService::getShopOrThrow(int shopId) {
    Shop* shop = shopRepository.findById(shopId);
    if (shop == nullptr)
        throw runtime_error("Shop not found");
    return *shop;
}

Product& ShopService::getProductOrThrow(int shopId, int productId) {
    Product* product = getShopOrThrow(shopId).findProduct(productId);
    if (product == nullptr)
        throw runtime_error("Product not found");
    return *product;
}

const vector<Shop>& ShopService::getAllShops() const { return shopRepository.getAll(); }

const Shop* ShopService::getShop(int shopId) { return shopRepository.findById(shopId); }

const Shop* ShopService::getShopOfOwner(int ownerId) {
    for (const Shop& shop : shopRepository.getAll()) {
        if (shop.getOwnerId() == ownerId)
            return &shop;
    }
    return nullptr;
}

void ShopService::ensureShopExists(int shopId) {
    getShopOrThrow(shopId);
}

const Product& ShopService::getProduct(int shopId, int productId) {
    return getProductOrThrow(shopId, productId);
}

int ShopService::createShop(const string& shopName, const string& ownerName,
                            const string& ownerEmail, const string& ownerPassword) {
    if (shopName.empty())
        throw invalid_argument("Shop name cannot be empty");

    int shopId = shopRepository.getNextId();
    // Önce sahip hesabı açılır (email hatalıysa mağaza da oluşturulmaz)
    int ownerId = authService.registerShopOwner(ownerName, ownerEmail, ownerPassword, shopId);
    shopRepository.add(Shop(shopId, shopName, ownerId));
    shopRepository.saveToFile();
    return shopId;
}

void ShopService::deleteShop(int shopId) {
    int ownerId = getShopOrThrow(shopId).getOwnerId();
    // Hazırlanmaya başlamamış / hazırlanan siparişler artık teslim edilemez
    orderService.cancelActiveOrders(shopId);
    shopRepository.remove(shopId);
    shopRepository.saveToFile();
    // Mağazası olmayan sahip hesabı da silinir (eski siparişler kayıtlı kalır)
    if (authService.getUserById(ownerId) != nullptr)
        authService.deleteUser(ownerId);
}

int ShopService::addProduct(int shopId, const string& name, double price, int stock) {
    if (name.empty())
        throw invalid_argument("Product name cannot be empty");
    if (price <= 0)
        throw invalid_argument("Price must be greater than 0");
    if (stock < 0)
        throw invalid_argument("Stock cannot be negative");

    Shop& shop = getShopOrThrow(shopId);
    int productId = shop.getNextProductId();
    shop.addProduct(Product(productId, name, price, stock));
    shopRepository.saveToFile();
    return productId;
}

void ShopService::removeProduct(int shopId, int productId) {
    getShopOrThrow(shopId).removeProduct(productId);
    shopRepository.saveToFile();
}

void ShopService::updatePrice(int shopId, int productId, double newPrice) {
    getProductOrThrow(shopId, productId).setPrice(newPrice);
    shopRepository.saveToFile();
}

void ShopService::addStock(int shopId, int productId, int amount) {
    if (amount < 1)
        throw invalid_argument("Amount must be greater than 0");
    getProductOrThrow(shopId, productId).increaseStock(amount);
    shopRepository.saveToFile();
}
