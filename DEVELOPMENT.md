# LLVM HelloWorld Pass 开发指南

一个简单的 LLVM Pass 示例，打印每个函数的名称。

## 项目结构

```
.
├── CMakeLists.txt          # CMake 构建配置
├── src/HelloWorld.cpp      # Pass 实现源码
├── include/HelloWorld.h    # Pass 头文件
├── test.c                  # 测试用的 C 程序
└── test.ll                 # test.c 的 LLVM IR
```

## 构建 Pass

```bash
# 创建构建目录并编译
mkdir -p build && cd build
cmake -DCMAKE_CXX_COMPILER=clang++ ..
make

# 生成的插件位于 build_cmake/LLVMHelloWorld.so
```

**注意**：为避免 LLVM 14 选项重复注册错误，已从 `CMakeLists.txt` 中移除 LLVM 库链接。如果需要 LLVM API 功能，请恢复链接。

## 测试 Pass

### 准备测试程序

生成 LLVM IR（不带 optnone 属性）：

```bash
clang -S -emit-llvm -O0 -Xclang -disable-O0-optnone test.c -o test.ll
```

### 运行 Pass

```bash
opt -load-pass-plugin=build/LLVMHelloWorld.so -passes=hello-world test.ll -disable-output
```

预期输出：
```
add
main
```

## 常用命令

### 构建

```bash
# 清理并重新构建
rm -rf build_cmake && mkdir build_cmake && cd build_cmake && cmake -DCMAKE_CXX_COMPILER=clang++ .. && make
```

### 生成 IR

```bash
# 基本 IR（无 optnone）
clang -S -emit-llvm -O0 -Xclang -disable-O0-optnone test.c -o test.ll

# 优化 IR
clang -S -emit-llvm -O1 test.c -o test-O1.ll
```

### 清理

```bash
# 清理构建产物
rm -rf build_cmake
rm -f *.o *.bc *.ll
```

## 扩展开发

### 添加新的 Pass

1. 创建 `src/NewPass.cpp` 和 `include/NewPass.h`
2. 在 `CMakeLists.txt` 的 `add_library` 中添加源文件
3. 实现 Pass 逻辑并注册插件

### 修改现有 Pass

修改 `src/HelloWorld.cpp` 中的 `run` 方法，然后重新构建测试。

## 常见问题

### 选项重复注册错误

LLVM 14 的已知问题，已在 `CMakeLists.txt` 中通过移除 LLVM 库链接修复。

### 插件加载失败

确保插件与 LLVM 版本兼容（当前为 14.0.0）。

### Pass 未生效

- 检查 IR 文件是否包含 `optnone` 属性（使用正确参数重新生成）
- 确认 Pass 名称匹配（插件中注册为 "hello-world"）

## 参考资料

- [LLVM Documentation: Writing an LLVM Pass](https://llvm.org/docs/WritingAnLLVMPass.html)
- [LLVM Documentation: New Pass Manager](https://llvm.org/docs/NewPassManager.html)
- [LLVM Documentation: CMake Integration](https://llvm.org/docs/CMake.html)

## 许可证

本项目仅供学习使用。