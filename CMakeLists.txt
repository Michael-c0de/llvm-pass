cmake_minimum_required(VERSION 3.13)
project(LLVMHelloWorldPass)

# 查找依赖包
find_package(ZLIB REQUIRED)

# 查找LLVM包
find_package(LLVM REQUIRED CONFIG)

message(STATUS "Found LLVM ${LLVM_PACKAGE_VERSION}")
message(STATUS "Using LLVMConfig.cmake in: ${LLVM_DIR}")

# 包含LLVM实用函数
include_directories(${LLVM_INCLUDE_DIRS})
add_definitions(${LLVM_DEFINITIONS})

# 获取LLVM库组件列表
llvm_map_components_to_libnames(LLVM_LIBS core)

# 设置C++标准
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 构建共享库
add_library(LLVMHelloWorld MODULE
  src/HelloWorld.cpp
)

# 包含头文件目录
target_include_directories(LLVMHelloWorld PRIVATE include)

# 链接LLVM库（注释掉以避免LLVM 14选项重复注册错误）
# target_link_libraries(LLVMHelloWorld PRIVATE
#   ${LLVM_LIBS}
# )

# 设置输出目录
set_target_properties(LLVMHelloWorld PROPERTIES
  LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
  PREFIX ""
)

# 安装目标（可选）
# install(TARGETS LLVMHelloWorld DESTINATION lib)