cmake_minimum_required(VERSION 3.16)
project(Hotel_Management VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Network Test Sql)
enable_testing()

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU")
    add_compile_options(--coverage -O0)
    add_link_options(--coverage)
endif()


add_library(hotel_core STATIC
    core/data/Room.h
    core/data/Guest.h
    core/data/Booking.h
    core/data/Service.h
    core/services/Pricecalculator.h
    core/services/Pricecalculator.cpp
    core/services/BookingManager.h
    core/services/BookingManager.cpp
    core/database/DatabaseManager.h
    core/database/DatabaseManager.cpp
    core/network/CurrencyService.h
    core/network/CurrencyService.cpp
    core/network/HotelClient.h
    core/network/HotelClient.cpp
)
target_include_directories(hotel_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/core
    ${CMAKE_CURRENT_SOURCE_DIR}/core/network
)
target_link_libraries(hotel_core PUBLIC Qt6::Core Qt6::Network Qt6::Sql)


add_executable(hotel_server
    server/main.cpp
    server/HotelServer.h
    server/HotelServer.cpp
)
target_link_libraries(hotel_server PRIVATE hotel_core)


add_executable(hotel_client
    client/main.cpp
    client/mainwindow.h
    client/mainwindow.cpp
)
target_link_libraries(hotel_client PRIVATE hotel_core Qt6::Widgets)

add_executable(tst_booking
    tests/tst_booking.h
    tests/tst_booking.cpp
)
target_link_libraries(tst_booking PRIVATE hotel_core Qt6::Test)
add_test(NAME tst_booking COMMAND tst_booking)