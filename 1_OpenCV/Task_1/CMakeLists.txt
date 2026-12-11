cmake_minimum_required(VERSION 3.10)
project(opencv_task_1 LANGUAGES CXX)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(OpenCV REQUIRED)
add_executable(part1_coin_extraction src/part1_coin_extraction.cpp)
target_link_libraries(part1_coin_extraction PRIVATE ${OpenCV_LIBS})
add_executable(part2_contour_area src/part2_contour_area.cpp)
target_link_libraries(part2_contour_area PRIVATE ${OpenCV_LIBS})