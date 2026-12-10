cmake_minimum_required(VERSION 4.3)
project(PdkProject)

set(CMAKE_CXX_STANDARD 20)

# --- Entities katmanı ---
add_library(Entities STATIC
        Entities/Product.cpp
        Entities/CartItem.cpp
        Entities/CartItem.h
        Entities/Cart.cpp
        Entities/Cart.h
)
target_include_directories(Entities PUBLIC Entities)

# --- DataAccess katmanı ---
#add_library(DataAccess STATIC
#        DataAccess/UserRepository.cpp
#)
#target_include_directories(DataAccess PUBLIC DataAccess)
#target_link_libraries(DataAccess PUBLIC Entities)

# --- Business katmanı ---
#add_library(Business STATIC
#        Business/AuthService.cpp
#)
#target_include_directories(Business PUBLIC Business)
#target_link_libraries(Business PUBLIC DataAccess)

# --- Presentation katmanı ---
#add_library(Presentation STATIC
#        Presentation/CustomerMenu.cpp
#)
#target_include_directories(Presentation PUBLIC Presentation)
#target_link_libraries(Presentation PUBLIC Business)

# --- Uygulama ---
add_executable(PdkProject main.cpp)
target_link_libraries(PdkProject PRIVATE Entities)   # sonra: Presentation