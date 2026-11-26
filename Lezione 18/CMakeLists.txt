cmake_minimum_required(VERSION 3.15)
project(Lezione18)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall")
# AddressSanitizer (Lezione 08)
add_compile_options(-fsanitize=address -g)
add_link_options(-fsanitize=address)
# qui una riga add_executable per esempio

add_executable(indici indici.cpp)
add_executable(capacita capacita.cpp)
add_executable(iteratori iteratori.cpp)
add_executable(riferimenti riferimenti.cpp)
add_executable(mappa mappa.cpp)
add_executable(cerca cerca.cpp)
add_executable(algoritmi algoritmi.cpp)
add_executable(lambda lambda.cpp)
add_executable(esercizio_conteggio esercizio_conteggio.cpp)    # esercizio
add_executable(esercizio_frequenze esercizio_frequenze.cpp)    # esercizio