cmake_minimum_required(VERSION 3.10)
project(point_stats LANGUAGES CXX)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ==========================================
# 第一步：创建静态库 (add_library)
# ==========================================

# 1. 创建核心库 core_lib
add_library(core_lib STATIC 
    modules/core/src/point.cpp 
    modules/core/src/vec_math.cpp
)
# 公开头文件路径（这样后面别的库才能找到 core 的头文件）
target_include_directories(core_lib PUBLIC modules/core/include)

# 2. 创建统计库 stats_lib
add_library(stats_lib STATIC 
    modules/stats/src/summary.cpp 
    modules/stats/src/bounding_box.cpp
)
# 声明 stats 依赖 core
target_include_directories(stats_lib PUBLIC modules/stats/include)
target_link_libraries(stats_lib PUBLIC core_lib) 

# 3. 创建 IO 库 io_lib
add_library(io_lib STATIC 
    modules/io/src/loader.cpp 
    modules/io/src/printer.cpp
)
target_include_directories(io_lib PUBLIC modules/io/include)
target_link_libraries(io_lib PUBLIC core_lib)

# ==========================================
# 第二步：创建可执行程序并链接库 (target_link_libraries)
# ==========================================

# 注意：现在 add_executable 里是不是清爽多了？只需要主文件！
add_executable(analyzer apps/analyzer/main.cpp)

# 把刚才打包好的三个库，链接给 analyzer
target_link_libraries(analyzer PRIVATE 
    core_lib
    stats_lib
    io_lib
)