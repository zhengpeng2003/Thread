#include<iostream>
#include<opencv2/opencv.hpp>
#include <windows.h>
#include <Vector>
using namespace std;
void Thread_work1(std::string name)
{
	for(int i=0;i<3;i++)
	{
		std::this_thread::sleep_for(std::chrono::seconds(1));
		std::cout << "this is " << name << std::endl;
	}
}
class Testclass
{
public:


	void operator()(std::string name)
	{
		while(1)
		{
			
			std::cout << "this is class " << name << std::endl;
			
		}
	}

};
void Thread_work2(std::string name)//detect
{

	std::cout << "this is class " << name << std::endl;

}
void Gethardware_concurrency()
{
	cout << "电脑可用线程"<<_Thrd_hardware_concurrency();
}
int Total = 1000;
mutex m1;//共享一把锁
void Addmoney(int money,string name)
{

	m1.lock();
	Total += money;
	cout << name <<"正在存钱"<< endl;
	this_thread::sleep_for(chrono::seconds(2));
	m1.unlock();
}
void Submoney(int money,string name)
{
	
	m1.lock();
	cout << name << "正在取钱" << endl;
	this_thread::sleep_for(chrono::seconds(2));
	if (Total > money)
	{
		Total -= money;
	}
	else
	{
		cout << "余额不足" << endl;

	}
	m1.unlock();
}
void Lock_graud(string name,int money)
{
	lock_guard<mutex> lock//这个是变量名
	(m1);
	//lock_guard 析构时自动解锁

	Total += money;
	cout << name << "正在存钱" << endl;
	this_thread::sleep_for(chrono::seconds(2));
}
mutex Deadlock1;
mutex Deadlock2;
void deadlock1()//这样子会死锁
{
	cout << "正在拿锁1" << endl;
	Deadlock1.lock();
	cout << "当前拿到了锁1" << endl;
	this_thread::sleep_for(chrono::seconds(1));
	cout << "正在拿锁2.........." << endl;
	Deadlock2.lock();
	cout << "当前拿到了锁2" << endl;

	Deadlock1.unlock();
	Deadlock2.unlock();
}
void deadlock2()
{
	cout << "正在拿锁2" << endl;
	Deadlock2.lock();
	cout << "当前拿到了锁2" << endl;
	this_thread::sleep_for(chrono::seconds(1));
	cout << "正在拿锁1.........." << endl;
	Deadlock1.lock();
	cout << "当前拿到了锁1" << endl;

	Deadlock1.unlock();
	Deadlock2.unlock();
}
void Avoiddeadlock1()//这样子会死锁
{
	cout << "正在拿锁1" << endl;
	Deadlock1.lock();//这个函数执行了才能继续往下走
	cout << "当前拿到了锁1" << endl;
	this_thread::sleep_for(chrono::seconds(1));
	cout << "正在拿锁2.........." << endl;
	Deadlock2.lock();
	cout << "当前拿到了锁2" << endl;

	Deadlock1.unlock();
	Deadlock2.unlock();
}
void Avoiddeadlock2()
{
	
	cout << "正在拿锁1" << endl;
	lock_guard<mutex> lock(Deadlock1);//守卫的作用
	cout << "当前拿到了锁1" << endl;
	this_thread::sleep_for(chrono::seconds(1));
	lock_guard<mutex> lock2(Deadlock2);
	cout << "正在拿锁1.........." << endl;
	cout << "当前拿到了锁2" << endl;
}
mutex unique_lock1;
void V_unique_lock(string name)
{
	unique_lock<mutex> temp(unique_lock1);
	cout << "当前还没有拿到锁:"<<name;
	
	cout << "拿到锁了:" << name;
	
}
void V_unique_lock2(string name)//可以延迟加锁
{
	unique_lock<mutex> temp(unique_lock1,defer_lock);
	this_thread::sleep_for(chrono::seconds(1));
	cout << "当前还没有拿到锁:" << name<<endl;
	temp.lock();
	cout << "拿到锁了:" << name << endl;
	this_thread::sleep_for(chrono::seconds(1));
}
mutex S_lock;
void V_shared_lock()
{
	std::shared_mutex
}
int main(int arg, char* argv[])
{

	//std::thread T1(Thread_work1, "test1");
	//std::thread T2(( Testclass()),"hello1");
	//std::thread T3{Testclass(),"hello2"};
	//thread T4 = move(T1);
	//T2 = move(T4);
	//T1.join();
	//T2.join();
	//T3.join();
	//T4.join();
	//std::thread T5(Thread_work2, "T5");
	//std::this_thread::sleep_for(std::chrono::seconds(2));
	//std::cout << "This is main" << std::endl;
	//T5.detach();//与主线程分离
	//std::thread T4([=](std::string name) {

	//	std::this_thread::sleep_for(std::chrono::seconds(2));
	//while (true)
	//	{
	//		std::cout << "this is lambda " << name << std::endl;
	//		std::this_thread::sleep_for(std::chrono::seconds(1));
	//	}
	//}, "T4");
	//T1.join();
	//T4.join();
	//std::this_thread::sleep_for(std::chrono::seconds(2));
	//std::cout << "This is main1" << std::endl;
	//std::this_thread::sleep_for(std::chrono::seconds(2));
	//std::cout << "This is main" << std::endl;
	//Gethardware_concurrency();
	//cout << "当前线程的id" << T1.get_id();//获取线程的id
	//T1.join();
	//thread T1 (Lock_graud,1000, "郑鹏");
	//thread T2(Lock_graud, 200000, "Yr");
	//T1.join();
	//T2.join();
	//thread T1(Avoiddeadlock1);
	//thread T2(Avoiddeadlock2);
	//T1.join();
	//T2.join();
	//vector<thread> Threads;
	//for (int i = 0;i < 10;i++)
	//{
	//	Threads.emplace_back(Thread_work1, "test1");
	//}
	////for (auto& temp : Threads)
	////{
	////	temp.join();
	////}
	//vector<thread> Threads;
	//thread  T2=move(Threads.back());
	//
	//Threads.pop_back();
	//Threads.push_back(move(T2));
	//
	//for (auto& temp : Threads)
	//{
	//	temp.join();
	//}
	thread T1(V_unique_lock2,"T1");
	thread T2(V_unique_lock2, "T2");
	T1.join();
	T2.join();
}