mini_shell
一个支持单条管道和重定向的mini shell
支持在x86_64 Linux系统上运行

支持功能
    内置exit cd pwd
    支持外部程序ls cat echo等
    输出重定向 >（覆盖） >>（追加）
    输入重定向 <
    单管道cmd1 | cmd2 管道两侧可以搭配重定向

依赖Linux平台,依赖posix系统调用fork、pipe、dup2、execvp，windows原生不能运行

编译：
    源码文件名假设为main.cpp，在源码所在目录执行：
        g++ -std=c++17 -Wall -Wextra main.cpp -o main

运行：
    ./main
    出现 mysh> 提示符就可以输入命令

退出：
    输入exit或者按ctrl + D

测试示例：
    mysh> ls -l
    mysh> echo hello > test.txt
    mysh> cat test.txt
    mysh> echo world >> test.txt
    mysh> exit


技术点：
	fork创建子进程，execvp替换进程映像，waitpid回收防止僵尸进程
	管道：pipe + dup2 父进程必须关闭管道两端，否则读端收不到EOF而卡死
	重定向：dup2把stdin/stdout指向文件
	cd是内建命令，必须在父进程执行（子进程chdir不影响父进程）

	管道死锁：父进程没有close(fds[1]),'ls | wc -l'会永远挂起
