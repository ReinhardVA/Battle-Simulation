cmake_minimum_required(VERSION 3.15)
project(BattleSim CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Alt klasörleri projeye dahil et
add_subdirectory(Core)
add_subdirectory(App)