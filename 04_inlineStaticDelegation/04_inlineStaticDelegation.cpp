#include <stdlib.h>
#include <stdio.h>
#include <string>
using namespace std;

inline void Hello()
{
	printf("Hello");
}

class Human
{
private:
	string name;
	int age;
	int weight;
	static int count;

public:
	Human() : name("no name"), age(0), weight(0) 
	{
		count++;
	}

	Human(const string& name) : Human()
	{
		if (name.empty()) return;
		this->name = name;
	}
	Human(const string& name, int age) : Human(name)
	{
		this->age = age;
	}
	Human(const string& name, int age, int weight) : Human(name, age)
	{
		this->weight = weight;
	}
	~Human()
	{
		count--;
	}
	void print()
	{
		printf("Name: %s, age: %d, weight: %d\n", 
			name.c_str(), age, weight);
	}
	void test()
	{
		printf("Test function:\n");
		this->print();
		printf("End of test\n");
	}
	static int getCount()
	{
		return count;
	}

};

int Human::count = 0;

int main()
{
	Human h;
	h.print();

	Human h1("Oleg");
	h1.print();

	Human h2("Inna", 15);
	h2.print();

	Human h3("Olga", 14, 45);
	h3.print();

	int a = 5; // Initialization with copying
	int num(5); // Прямая инициализация
	int digit{ 5 }; // Унифицированная инициализация 

	printf("Num of humans: %d", Human::getCount());

	return 0;
}
