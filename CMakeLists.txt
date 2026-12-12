cmake_minimum_required(VERSION 4.3)
project(PdkProject)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra)

# --- Entities katmanı ---
add_library(Entities STATIC
        Entities/Product.cpp
        Entities/CartItem.cpp
        Entities/CartItem.h
        Entities/Cart.cpp
        Entities/Cart.h
        Entities/OrderStatus.cpp
        Entities/Payment.cpp
        Entities/CashOnDelivery.cpp
        Entities/CardPayment.cpp
        Entities/CreditCard.cpp
        Entities/DebitCard.cpp
        Entities/Order.cpp
        Entities/Shop.cpp
        Entities/User.cpp
        Entities/Customer.cpp
        Entities/ShopOwner.cpp
        Entities/Admin.cpp
)
target_include_directories(Entities PUBLIC Entities)

# --- DataAccess katmanı ---
add_library(DataAccess STATIC
        DataAccess/FileHelper.cpp
        DataAccess/UserRepository.cpp
        DataAccess/ShopRepository.cpp
        DataAccess/OrderRepository.cpp
)
target_include_directories(DataAccess PUBLIC DataAccess)
target_link_libraries(DataAccess PUBLIC Entities)

# --- Business katmanı ---
add_library(Business STATIC
        Business/AuthService.cpp
        Business/CartService.cpp
        Business/OrderService.cpp
        Business/ShopService.cpp
        Business/RatingService.cpp
        Business/DataSeeder.cpp
)
target_include_directories(Business PUBLIC Business)
target_link_libraries(Business PUBLIC DataAccess)

# --- Presentation katmanı ---
add_library(Presentation STATIC
        Presentation/InputHelper.cpp
        Presentation/Menu.cpp
        Presentation/MainMenu.cpp
        Presentation/CustomerMenu.cpp
        Presentation/ShopOwnerMenu.cpp
        Presentation/AdminMenu.cpp
)
target_include_directories(Presentation PUBLIC Presentation)
target_link_libraries(Presentation PUBLIC Business)

# --- Uygulama ---
add_executable(PdkProject main.cpp)
target_link_libraries(PdkProject PRIVATE Presentation)