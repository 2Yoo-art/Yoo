#include <iostream>
#include <cstring>
#include <utility>
#include <new>


//template模板 typename T表示T是一个类型
template <typename T>
class my_vector {
private:
	T* data;
	size_t sz;//已经存入元素数量
	size_t cap;//一共能放多少元素

public:
	//构造函数，初始化，比赋值效率高
	my_vector():data(nullptr),sz(0),cap(0) {}

	//构析函数
	~my_vector(){
		//如果是string这种类型，要逐个调用它的构析函数
		for(size_t i = 0;i < sz;++i){
			data[i].~T();
		}
		operator delete(data);
	}

	//拷贝构造 深拷贝
	my_vector(const my_vector& other):data(nullptr),sz(0),cap(0){
		//加上this->推迟到实例化再解析
		this->reserve(other.cap);//增加内存空间到能放下other的元素数量
		for(size_t i = 0;i < other.sz;++i){
			new (data+i) T(other.data[i]);
		}
		sz = other.sz;
	}

	//拷贝赋值
	my_vector& operator=(const my_vector& other){
		//要求返回引用this是指针，所以解指针返回
			//如果不先判断是不是自己，下面就会先把自己data删除了
		if(this == &other) return *this;

		for(size_t i = 0;i < sz;++i)
		{
		data[i].~T();
		}
		operator delete(data);
		data = nullptr;
		sz = 0;
		cap = 0;
		
		this->reserve(other.cap);
		for(size_t i = 0;i < other.sz;++i)
		{
			new (data+i) T(other.data[i]);
		}
		sz = other.sz;
		return *this;
	}

	//移动构造
	my_vector(my_vector&& other) noexcept: data(other.data),sz(other.sz),cap(other.cap){
		other.data = nullptr;
		other.sz = other.cap = 0;
	}
	//移动拷贝
	my_vector& operator=(my_vector&& other) noexcept{
		if(this != &other){
			//手动构析所有元素，然后释放内存
			for(size_t i = 0;i < sz;++i) data[i].~T();
			//只归还内存，不需要二次构析
			operator delete(data);
			data = other.data;
			sz = other.sz;
			cap = other.cap;
			other.data = nullptr;
			other.sz = other.cap = 0;
		}
		return *this;
	}

	
	//预留容量
	void reserve(size_t new_cap){
		if(new_cap <= cap) return;

					//强制转换成T类型的指针
									//operator new只分配内存不调用T的构造函数
		T* new_data = static_cast<T*>(operator new(sizeof(T)*new_cap));
		
		for(size_t i = 0;i < sz;++i)
		{
			//placement new 直接在new_data + i上构造对象，不申请新内存
				//new(准备好的内存地址)T(参数)
			new (new_data + i) T(data[i]);
		}
		//手动释放原本构造过的元素
		for(size_t i = 0;i < sz;++i)
		{
			data[i].~T();
		}
		//因为上面用的是operator new构造所以这里要配套
		operator delete(data);
		
		data = new_data;
		cap = new_cap;
	}

	//emplace_back在容器内存就地构造
	template<typename... Args>
					//...参数包 template<typename... Args>，args表示模板参数包代表一堆类型
					//Args&&... args是函数参数包，代表一堆函数参数
						//模板推导里T&&表示万能引用 传左值T& 传右值T&&
	void emplace_back(Args&&... args){
		if(sz == cap){
						//cap为0则变成1,不为0则变成原来二倍
							//×2是为了让扩容发生次数变少，时间复杂度接近O(1)
			size_t new_cap = cap == 0 ? 1 : cap*2;
			reserve(new_cap);
		}
		//拷贝构造/移动构造都是T的函数 传进左值拷贝构造 传进右值移动构造
						//将args转发到T
		new(data + sz) T(std::forward<Args>(args)...);
		sz++;
	}
	

	//尾部添加
	void push_back(const T& val){
		emplace_back(val);
	}
	void push_back(T&& val){
		//强制转化成右值
		emplace_back(std::move(val));
	}
	
	size_t size() const{
		return sz;
	}

	//删除最后一个元素
	void pop_back()
	{
		if(sz==0) return;
		--sz;
		data[sz].~T();
	}

	//返回容量
	size_t capacity() const{
		return cap;
	}

	//下标
	T& operator[](size_t idx){
		return data[idx];
	}
	const T& operator[](size_t idx) const{
		return data[idx];
	}

	//迭代器
	using iterator = T*;//用iterator指代T*
	using const_iterator = const T*;

	iterator begin(){
		return data;
	}
	iterator end(){
		return data+sz;//返回尾后指针，不存放有效元素
	}

	const_iterator begin() const{
		return data;
	}
	const_iterator end() const{
		return data+sz;
	}
};


int main()
{
	my_vector<int> v;
	v.push_back(10);
	v.push_back(20);
	v.push_back(30);

	for(size_t i = 0;i < v.size();++i)
	{
		std::cout<<v[i]<<std::endl;
	}

	my_vector<int> v2 = v;
	v2[0] = 999;
	v2.push_back(1000);
	for(size_t i = 0;i < v2.size();++i)
	{
		std::cout<<v2[i]<<std::endl;
	}

	//等价于auto it = v.begin();auto end_it = v.end();for(;it!=end_it;++it){auto x = *it}
	for(auto& x:v){
		std::cout<<x<<" ";
	}


	return 0;
}
