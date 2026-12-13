cmake_minimum_required(VERSION 3.27)

set(YEAR_FOLDER ${CMAKE_CURRENT_SOURCE_DIR} )

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_C_COMPILER /opt/homebrew/Cellar/llvm/23.1.6/bin/clang)
set(CMAKE_CXX_COMPILER /opt/homebrew/Cellar/llvm/23.1.6/bin/clang++)

add_compile_options(-fconstexpr-steps=0)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++2c -Wall -Wextra")

function(add_puzzle TARGET_NAME )
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/${TARGET_NAME})
add_executable(${TARGET_NAME} "${CMAKE_CURRENT_SOURCE_DIR}/${TARGET_NAME}/main.cpp")
endfunction()

add_puzzle(01)
add_puzzle(02)
add_puzzle(03)
add_puzzle(04)
add_puzzle(05)
add_puzzle(06)
add_puzzle(07)
add_puzzle(08)
add_puzzle(09)
add_puzzle(10)
add_puzzle(11)
