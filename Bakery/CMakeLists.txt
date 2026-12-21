cmake_minimum_required(VERSION 3.10)
project(Bakery)
set(CMAKE_CXX_STANDARD 14)
add_executable(Bakery main.cpp DailyStock.cpp Product.cpp Order.cpp OrdersManager.cpp
        Admin.cpp AdminFunctions.cpp Customer.cpp)
