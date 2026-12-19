# mini_STL

从零手写的 C++ 小型 STL 学习项目：自己实现 `my_string`、`my_vector<T>`、`my_uniqueptr<T>`，用来理解 **内存管理、对象生命周期、拷贝控制（三/五法则）、移动语义、模板** 背后的机制。

> 仅用于学习，不追求完整复刻标准库。

## 项目内容

| 文件 | 组件 | 说明 |
|---|---|---|
| `STL_mystring.cpp` | `my_string` | 动态字符串：深拷贝、移动语义、运算符重载 |
| `STL_myvector.cpp` | `my_vector<T>` | 模板动态数组：`operator new` + placement new、扩容、`emplace_back` |
| `STL_myuniqueptr.cpp` | `my_uniqueptr<T>` | 独占所有权智能指针：禁止拷贝、支持移动、RAII 自动释放 |

## 功能

### my_string
- 构造 / 析构，深拷贝构造与拷贝赋值（含自赋值检查）
- 移动构造、移动赋值（`noexcept`）
- `operator+`、`operator+=`、`operator==`、`operator!=`
- `operator[]`（含 const 重载）、`operator<<`
- `size()`、`c_str()`

### my_vector<T>
- 动态扩容（容量翻倍），`size()` / `capacity()`
- `operator new` 分配原始内存 + placement new 构造对象，`operator delete` 归还内存
- 拷贝构造、拷贝赋值、移动构造、移动赋值
- `push_back` / `pop_back`
- `emplace_back`：可变参数模板 + `std::forward` 原地构造
- `operator[]`（含 const 重载）、迭代器 `begin()` / `end()`，支持范围 for

### my_uniqueptr<T>
- 禁止拷贝，支持移动构造 / 移动赋值
- `operator*`、`operator->`、`get()`
- 析构自动 `delete`

## 编译与运行

环境：Linux + g++（C++17 或以上）。每个文件都是独立可编译的小 demo，自带 `main()`：

```bash
g++ -std=c++17 -Wall -Wextra -g STL_mystring.cpp   -o mystring   && ./mystring
g++ -std=c++17 -Wall -Wextra -g STL_myvector.cpp   -o myvector   && ./myvector
g++ -std=c++17 -Wall -Wextra -g STL_myuniqueptr.cpp -o myuniqueptr && ./myuniqueptr
```

推荐再开 sanitizer 检查内存问题：

```bash
g++ -std=c++17 -g -fsanitize=address,undefined STL_myvector.cpp -o myvector && ./myvector
```

## 设计要点

- **深拷贝 vs 浅拷贝**：`my_string` 拷贝构造时重新分配一块内存并复制内容，避免两个对象共享同一块内存导致 double free。
- **三/五法则**：析构、拷贝构造、拷贝赋值、移动构造、移动赋值全部手写。
- **自赋值安全**：`operator=` 先判断 `this == &other`，避免先释放自己再读自己。
- **内存分配与对象构造分离**：`my_vector` 用 `operator new` 只拿原始内存，placement new 在指定地址构造 `T`；`operator delete` 不会调用析构，所以析构时要手动对每个已构造元素调用 `~T()`。
- **`emplace_back`**：通过可变参数模板 + `std::forward<Args>(args)...` 在容器内存里直接构造对象，避免临时对象。
- **迭代器**：`my_vector` 的迭代器就是 `T*`，`begin()/end()` 天然支持范围 for。

## 待完善

- [ ] `my_vector::reserve` 扩容时改用 `T(std::move(data[i]))` 移动旧元素
- [ ] `my_vector` 扩容过程的异常安全
- [ ] `my_uniqueptr` 补充 `reset()` / `release()` / `operator bool` 及测试
- [ ] `my_shared_ptr` + `my_weak_ptr`（引用计数、控制块、弱引用）
- [ ] 统一测试用例（GoogleTest 或 assert）

## 目录结构

```
mini_STL/
├── STL_mystring.cpp
├── STL_myvector.cpp
├── STL_myuniqueptr.cpp
└── README.md
```
