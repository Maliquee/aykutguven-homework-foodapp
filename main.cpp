#include <iostream>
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
    return 0;
}
