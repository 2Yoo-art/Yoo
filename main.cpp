#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <filesystem>
#include <unistd.h>
#include <sys/wait.h>
#include <cstdio>
#include <fcntl.h>

//返回一个vector数组装着多个string类型  传入引用指向一个只读字符串的地址
std::vector<std::string> parse(const std::string& line)
{
	std::vector<std::string> agrs;
	std::istringstream iss(line);//将整行输入的line拆分成类似cin输入
	std::string w;
	while(iss>>w)//>>提取运算符 从iss里面读取一段内容放进这个string里面
	{
		agrs.push_back(w);//容器末尾追加一个函数
	}
	return agrs;
}

//重定向
void handle_redir(std::vector<std::string>& args)
{
	for(int i = 0;i < (int)args.size();++i)
	{
		if(args[i] == ">" || args[i] == ">>" || args[i] == "<"){
			if(i + 1 >= (int)args.size()){
				std::cerr<<"重定向缺少文件名\n";//cerr表示标准错误输出
				_exit(1);
			}
			std::string fname = args[i+1];//复制一个文件名fname

			int fd;
			if(args[i] == ">"){
					//open成功返回非负整数，即文件描述符
									  //只写打开  不存在就新建 已存在文件清空
									  //0644只有不存在的时候才用新建文件的权限
						//c_str将文件转化成char*传给open()
				fd = open(fname.c_str(),O_WRONLY | O_CREAT | O_TRUNC,0644);
				if(fd < 0){
					perror("open");
					_exit(1);
				}
				dup2(fd,STDOUT_FILENO);//把标准输出指向这个fd文件描述符
			}
			else if(args[i] == ">>"){
														   //从文件结尾追加，而不清空文件
				fd = open(fname.c_str(),O_WRONLY | O_CREAT | O_APPEND,0644);
				if(fd < 0){
					perror("open");
					_exit(1);
				}
				dup2(fd,STDOUT_FILENO);
			}
			else if(args[i] == "<"){
					//打开文件，只读
				fd = open(fname.c_str(),O_RDONLY);
				if(fd < 0){
					perror("open");
					_exit(1);
				}
				dup2(fd,STDIN_FILENO);
			}
			close(fd);
			//删除i和i+1两个元素，execvp不需要重定向符号和后面的文件名
			args.erase(args.begin() + i,args.begin() + i + 2);
			--i;
		}
	}
}

//执行外部命令
void rum_external(std::vector<std::string> args)
{
	pid_t pid = fork();//文件进程ID

	//子进程创建成功之后，子进程进入pid==0,通过execvp替换执行程序
	//父进程进入else等待子进程完成
	if(pid < 0){
		perror("fork");//打印系统报错
	}
	else if(pid == 0){
		handle_redir(args);
				
		std::vector<char*> argv;
		for(auto& s : args)
		{
			argv.push_back(s.data());//将s转化成char*类型指针装进argv里面
		}
		argv.push_back(nullptr);//结尾补上空指针
		
		
		//传入第一个元素作为运行程序名  data()返回vector底层数组首地址，参数
		//execvp会直接替换子程序，如果接着往下走说明替换失败
		//通过操作系统夹在外部程序
		execvp(argv[0],argv.data());
		perror("execvp");
		_exit(1);//让内核直接结束进程
	}
	else{
		//pid表示等待哪个进程
		//status存放退出结果
		//0表示主程序阻塞等待子程序结束
		int status;
		waitpid(pid,&status,0);//不写这个那么子程序进行结束没有回收变成僵尸进程
	}
}

//管道
void run_two_pipe(std::vector<std::string> a,std::vector<std::string> b)
{
	//读端等待EOF实际上就是等待所有写端关闭

	int fds[2];//fd文件描述符，进程用它表示一个已经打开的东西
	pipe(fds);

	//开两个命令，1写端，2读端
	pid_t p1 = fork();	
	if(p1 == 0)
	{
		dup2(fds[1],STDOUT_FILENO);//把子进程1的标准输出指向管道的写端

		//只有当指向管道写端的所有fd都关闭，读端才会关闭
		close(fds[0]);
		close(fds[1]);//已经复制了一份指向管道写端，原来的fds的描述关闭
		handle_redir(a);//重定向

		std::vector<char*> argv;
		for(auto& s:a)
		{
			argv.push_back(s.data());
		}
		argv.push_back(nullptr);
		execvp(argv[0],argv.data());//通过这个函数执行
		perror("execvp");//没有替换成功报错
		_exit(1);
	}
	pid_t p2 = fork();
	if(p2 == 0)
	{
		dup2(fds[0],STDIN_FILENO);//复制一份指向管道读端
		close(fds[0]);
		close(fds[1]);
		handle_redir(b);

		std::vector<char*> argv;
		for(auto& s:b)
		{
			argv.push_back(s.data());
		}
		argv.push_back(nullptr);
		execvp(argv[0],argv.data());
		perror("execvp");
		_exit(1);
	}

	//父进程关闭，否则读端拿不到结束EOF卡死
	close(fds[0]);
	close(fds[1]);

	waitpid(p1,nullptr,0);
	waitpid(p2,nullptr,0);
}


int main()
{
	std::string line;//读取
	while(true)//持续读入
	{
		std::cout<<"mysh> "<<std::flush;//立即输出
		if(!std::getline(std::cin,line)) break;//读取失败跳出循环ctrl+D
		if(line.empty()) continue;//读取为空

		std::vector<std::string> segs;
		std::istringstream iss(line);
		std::string seg;
		while(std::getline(iss,seg,'|'))
		{
			segs.push_back(seg);//分成segs[0]和segs[1]两行
		}

		if(segs.size() == 1)//根据数量处理
		{
			auto args = parse(line);//自动判断这个返回值类型
			if(args.empty()) continue;

			if(args[0] == "exit") break;//退出命令
			if(args[0] == "cd"){//切换当前工作目录
				if(args.size() < 2){
					std::cerr<<"cd:缺少路径\n";
				}
					  //chdir修改调用自己进程的当前工作目录,成功返回0,失败返回-1
									//c_str()修改string类型变成const char*
				else if(chdir(args[1].c_str()) != 0){
					perror("cd");//输出系统自带的错误说明
				}
				continue;//cd不能在fork()等子进程中使用
			}
			if(args[0] == "pwd"){
				//通过系统文件库调用函数打印路径
				std::cout<<std::filesystem::current_path() <<"\n";
				continue;
			}
			rum_external(args);
		}
		else if(segs.size() == 2)
		{
			auto cmd1 = parse(segs[0]);
			auto cmd2 = parse(segs[1]);
			run_two_pipe(cmd1,cmd2);
		}		
	}
	return 0;
}
