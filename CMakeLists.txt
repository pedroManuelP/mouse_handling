cmake_minimum_required(VERSION 3.14)
project(mouse_handling LANGUAGES CXX)

find_package(OpenCV REQUIRED)

add_executable(mouse_handling mouse_handling.cpp)
target_include_directories(mouse_handling PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(mouse_handling PRIVATE ${OpenCV_LIBS})