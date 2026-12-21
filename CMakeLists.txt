cmake_minimum_required(VERSION 4.3)
project(Bakery_Management_System)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(Bakery_Management_System
        LinkedList.cpp
        Order.cpp
        OrdersManager.cpp
        Order.h
        OrdersManager.hpp
        Ordering_Test_main.cpp
        Ordering_Test_main.h
        Product.cpp
        Product.h
)
