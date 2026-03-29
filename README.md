# LLVM HelloWorld Pass 示例

这是一个简单的 LLVM Pass 示例项目，用于学习 LLVM Pass 开发。

## 快速开始

### 构建

```bash
# 使用 CMake（推荐）
mkdir -p build_cmake && cd build_cmake
cmake -DCMAKE_CXX_COMPILER=clang++ ..
make

# 或使用 Makefile
make
```

### 测试

```bash
# 运行 HelloWorld Pass
opt -load-pass-plugin=build_cmake/LLVMHelloWorld.so -passes=hello-world test.ll -disable-output
```

## 项目结构

- `src/HelloWorld.cpp` - Pass 实现
- `include/HelloWorld.h` - Pass 头文件
- `test.c` - 测试程序
- `CMakeLists.txt` - CMake 构建配置
- `Makefile` - 传统 Makefile 构建
- `DEVELOPMENT.md` - 详细开发指南

## 详细指南

更多开发命令和使用示例，请参阅 [DEVELOPMENT.md](DEVELOPMENT.md)。

## 许可证

仅供学习使用。