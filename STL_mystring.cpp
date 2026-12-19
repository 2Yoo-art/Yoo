#include <iostream>
#include <cstring>

class my_string {
//私有
private://标记两个变量外面不能直接改
		char* data;//存字符串的内容
		size_t len;//字符串有效长度

//公开
public:
	//构造函数，创建对象时自动调用，不传参数默认空字符串
	my_string(const char* str = ""){
		len = std::strlen(str);
		data = new char[len+1];
		std::strcpy(data,str);
	}

	//深拷贝 
	//防止遇到my_string a(string b)的时候，两个string会指向同一块内存地址，重复delete时候程序会崩溃
	my_string(const my_string& other){
		len = other.len;
		data = new char[len+1];
		std::strcpy(data,other.data);
	}

	//拷贝复制运算符
			//&传引用是为了避免复制对象，防止拷贝构造无限递归
	my_string& operator=(const my_string& other)
	{
		//自己赋值自己
		if(this == &other) return *this;

		delete[] data;//先释放原来空间，防止内存泄露
		len = other.len;
		data = new char[len+1];
		std::strcpy(data,other.data);
		return *this;//写成void可以支持单次赋值，但是如果遇到a=b=c的时候b=c没有return,不能进行多次赋值
	}

	//移动构造
								//noexcept承诺这个函数不会抛出异常,比如new可能抛出bad_alloc
										//初始化阶段data=other.data
	my_string(my_string&& other) noexcept:data(other.data),len(other.len){
		other.data = nullptr;
		other.len = 0;
	}
	//移动赋值
	my_string& operator=(my_string&& other) noexcept{
		if(this != &other){
			delete[] data;//释放自己
			data = other.data;//接管对方
			len = other.len;
			
			other.data = nullptr;
			other.len = 0;
		}
		return *this;
	}

	//==判断
	bool operator==(const my_string& other) const{
		if(len != other.len) return false;
		//==0为真返回true
		return std::strcmp(c_str(),other.c_str()) == 0;
	}
	//!=判断
	bool operator!=(const my_string& other) const{
		return !(*this == other);
	}
	
	//+=返回自己
	my_string& operator+=(const my_string& other){
		size_t new_len = len + other.len;
		char* new_data = new char[new_len+1];
		std::strcpy(new_data,c_str());
		std::strcat(new_data,other.c_str());
		delete[] data;
		data = new_data;
		len = new_len;
		return *this;
	}

	//+拼接
	my_string operator+(const my_string& other) const{
		//复用自己
		my_string res(*this);
		res += other;
		return res;
	}

	//构析函数  对象销毁的时候自动销毁
	~my_string(){
		delete[] data;
	}

	//长度（只读）
	size_t size() const{
		return len;
	}

	//c_str() 返回只读的指针类型
	const char* c_str() const{
		return data ? data : "";
	}

	//[]下标
	char& operator[](size_t idx){
		return data[idx];
	}
	const char& operator[](size_t idx) const{
		return data[idx];
	}




	//输出重载  按参数匹配，不同参数类型对应不同重载函数，相互独立
	//写成全局友元是因为a << b被读成a.operator(b)左边的对象是调用者。
	//friend全局函数 ostream输出流类型(cout) 
						//operator<<重载<<运算符
	friend std::ostream& operator<<(std::ostream& os,const my_string& s){
		os << s.c_str();
		return os;//最后将流返回出去，给链式输出继续使用
	}
	//也就是cout<<s == operator<<(cout,s);
	
};

int main()
{
	my_string s1("hello");
	my_string s2 = s1;
	s2[0] = 'H';
	my_string s3("Test");
	s3 = s2;
	
	
	std::cout<<s1<<"  "<<s1.size()<<std::endl;
	std::cout<<s2<<std::endl;
	std::cout<<s3<<std::endl;
	std::cout<<s1<<"|"<<s2<<"|"<<s3<<std::endl;	
	
	return 0;
}
