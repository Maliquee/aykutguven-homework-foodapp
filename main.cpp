#include <iostream>
#include "Cart.h"
#include "CartItem.h"
#include "Product.h"
using namespace std;

int main() {
    // Test: create a product and check stock operations
    Product lahmacun(1, "Lahmacun", 80.0, 20);

    cout << lahmacun.getName() << " - " << lahmacun.getPrice() << " TL\n";

    if (lahmacun.isInStock(3))
        lahmacun.decreaseStock(3);

    cout << "Remaining stock: " << lahmacun.getStock() << "\n";
    CartItem item(1,"Lahmacun", 80.0,3);
    cout<<item.getProductName() << " x" <<item.getQuantity() << " = " << item.getSubtotal() << "TL\n";

    Product ayran(2, "Ayran", 20.0, 50);

    Cart cart;
    cart.addItem(1, lahmacun, 2);
    cart.addItem(1, ayran, 2);
    cart.addItem(1, lahmacun, 1);

    for (const CartItem& ci : cart.getItems())
        cout << ci.getProductName() << " x" << ci.getQuantity()
             << " = " << ci.getSubtotal() << " TL\n";

    cout << "Total: " << cart.getTotal() << " TL\n";

    return 0;
}
