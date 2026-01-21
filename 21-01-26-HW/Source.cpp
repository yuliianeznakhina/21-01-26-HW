#include <iostream>
#include <fstream>
#include <thread>
#include <windows.h>
#include <mutex>
using namespace std;

mutex m;

void Read()
{
	m.lock();
	ifstream text("text.txt");
	char line[100] = {};
	while (!text.eof())
	{
		text.read(line, 100);
	}
	for (int i = 0; i < 100; i++)
	{
		cout << line[i];
	}
	m.unlock();
}

void Write()
{
	m.lock();
	ofstream text("text.txt");
	for (int i = 0; i < 20; i++)
	{
		int buff = rand() % 11;
		text << buff << "\n";
	}
	m.unlock();
}

int main()
{
	ofstream text("text.txt");
	thread t1(Write);
	Sleep(200);
	thread t2(Read);

	t1.join();
	t2.join();

	cout << "\nAll threads ended.\n";
}