#include <stdlib.h>
#include <stdio.h>
#include <string>
using namespace std;

class PhoneBook
{
private:
	string name;
	string homePhone;
	string workPhone;
	string addInfo;

	static int count;
public:
	PhoneBook() : name("empty"), homePhone("empty"),
		workPhone("empty"), addInfo("empty") 
	{
		count++;
	}
	PhoneBook(string name) : PhoneBook()
	{
		this->name = name;
	}
	PhoneBook(string name, string homePhone) : PhoneBook(name)
	{
		this->homePhone = homePhone;
	}

	PhoneBook(string name, string homePhone, string workPhone) 
				: PhoneBook(name, homePhone)
	{
		this->workPhone = workPhone;
	}
	PhoneBook(string name, string homePhone,
				string workPhone, string addInfo) 
				: PhoneBook(name, homePhone, workPhone)
	{
		this->addInfo = addInfo;
	}
	~PhoneBook()
	{
		count--;
	}

	static int getCount()
	{
		return count;
	}

	void print()
	{
		printf("Name: %s, home num: %s, work num: %s, add info: %s\n",
			name.c_str(), homePhone.c_str(), 
			workPhone.c_str(), addInfo.c_str());
	}

};

int PhoneBook::count = 0;

int main()
{
	PhoneBook pb1("1");
	pb1.print();
	PhoneBook pb2("11", "22");
	pb2.print();
	PhoneBook pb3("33", "44", "55");
	pb3.print();
	PhoneBook pb4("66", "77", "88", "99");
	pb4.print();

	printf("Count^ %d", PhoneBook::getCount());

	return 0;
}