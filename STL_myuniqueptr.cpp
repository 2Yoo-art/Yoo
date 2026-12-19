//智能指针
#include <iostream>

template <typename T>
class my_uniqueptr
{
private:
	T* ptr = nullptr;

public:
	//构造函数
	//explicit禁止隐式转换				   把ptr赋值成p
	explicit my_uniqueptr(T* p = nullptr) : ptr(p) {}

	//拷贝赋值
		//传引用显式删掉这个函数，unique_ptr规则独占
	my_uniqueptr(const my_uniqueptr&) = delete;

	//重载赋值
	my_uniqueptr& operator=(const my_uniqueptr&) = delete;

	//移动构造
	my_uniqueptr(my_uniqueptr&& other) noexcept:ptr(other.ptr){
		other.ptr = nullptr;
	}

	//移动赋值
	my_uniqueptr& operator=(my_uniqueptr&& other) noexcept{
		if(this != &other){
			delete ptr;
			ptr = other.ptr;
			other.ptr = nullptr;
		}
		return *this;
	}

	//构析函数
	~my_uniqueptr(){
		delete ptr;
	}
	T& operator*()const {return *ptr;}
		//cpp里面会拿到这个函数返回的指针再继续->访问对象里面的成员
	T* operator->()const {return ptr;}
	T* get() const {return ptr;}
};

int main()
{

	return 0;
}
