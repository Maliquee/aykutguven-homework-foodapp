#include "CartService.h"
#include <stdexcept>
using namespace std;

CartService::CartService(ShopRepository& shopRepository) : shopRepository(shopRepository) {}

Product& CartService::getProductOrThrow(int shopId, int productId) {
    Shop* shop = shopRepository.findById(shopId);
    if (shop == nullptr)
        throw runtime_error("Shop not found");
    Product* product = shop->findProduct(productId);
    if (product == nullptr)
        throw runtime_error("Product not found");
    return *product;
}

void CartService::addToCart(Cart& cart, int shopId, int productId, int quantity) {
    if (quantity < 1)
        throw invalid_argument("Quantity must be greater than 0");
    // Ürün ID'leri mağazaya özel; bu yüzden mağaza kontrolü stok kontrolünden önce yapılmalı
    if (!cart.isEmpty() && cart.getShopId() != shopId)
        throw runtime_error("Cart contains products from another shop");

    Product& product = getProductOrThrow(shopId, productId);
    // Sepetteki mevcut adet + eklenen adet stoğu aşamaz
    int totalQuantity = cart.getQuantityOf(productId) + quantity;
    if (!product.isInStock(totalQuantity))
        throw runtime_error("Not enough stock (available: " + to_string(product.getStock()) + ")");

    cart.addItem(shopId, product, quantity);   // başka mağazadansa Cart hata fırlatır
}

void CartService::ensureInCart(const Cart& cart, int productId) const {
    if (cart.getQuantityOf(productId) == 0)
        throw runtime_error("Product is not in cart");
}

void CartService::updateQuantity(Cart& cart, int productId, int newQuantity) {
    ensureInCart(cart, productId);

    Product& product = getProductOrThrow(cart.getShopId(), productId);
    if (!product.isInStock(newQuantity))
        throw runtime_error("Not enough stock (available: " + to_string(product.getStock()) + ")");

    cart.updateQuantity(productId, newQuantity);
}

void CartService::removeFromCart(Cart& cart, int productId) {
    ensureInCart(cart, productId);
    cart.removeItem(productId);
}
