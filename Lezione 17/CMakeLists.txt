cmake_minimum_required(VERSION 3.15)
project(Lezione17)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall")
# AddressSanitizer (Lezione 08)
add_compile_options(-fsanitize=address -g)
add_link_options(-fsanitize=address)
# qui una riga add_executable per esempio
add_executable(pesi main_pesi.cpp)
add_executable(anticipato anticipato.cpp)
add_executable(unico unico.cpp)
add_executable(cedere cedere.cpp)
add_executable(condiviso condiviso.cpp)
add_executable(esercizio_rete esercizio_rete.cpp)        # esercizio
add_executable(esercizio_albero esercizio_albero.cpp)    # esercizio facoltativo