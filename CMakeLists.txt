cmake_minimum_required(VERSION 3.10)
project(WarehouseSystem)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(WarehouseSystem 
    src/main.cpp 
    src/Produs.cpp 
    src/Depozit.cpp 

    
    src/Furnizor.cpp
)
