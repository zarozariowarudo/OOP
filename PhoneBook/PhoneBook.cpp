#include <stdlib.h>
#include <stdio.h>
#include <string>
using namespace std;

class PhoneBook
{
private:
	typedef struct
	{
		string name;
		string homePhone;
		string workPhone;
		string addInfo;
	} abonent;

	int abonentNum = 5;
	abonent* abonentList = (abonent*)malloc(sizeof(abonent) * abonentNum);

	static int count;
public:
	PhoneBook() 
	{
		for (int i = 0; i < abonentNum; i++)
		{
			abonentList[i].name = "empty";
			abonentList[i].homePhone = "empty";
			abonentList[i].workPhone = "empty";
			abonentList[i].addInfo = "empty";
		}
		count++;
	}
	PhoneBook(int idx, string name) : PhoneBook()
	{
		this->abonentList[idx].name = name;
	}
	PhoneBook(int idx, string name, string homePhone) 
				: PhoneBook(idx, name)
	{
		this->abonentList[idx].homePhone = homePhone;
	}

	PhoneBook(int idx, string name, 
				string homePhone, string workPhone) 
				: PhoneBook(idx, name, homePhone)
	{
		this->abonentList[idx].workPhone = workPhone;
	}
	PhoneBook(int idx, string name, string homePhone,
				string workPhone, string addInfo) 
				: PhoneBook(idx, name, homePhone, workPhone)
	{
		this->abonentList[idx].addInfo = addInfo;
	}
	~PhoneBook()
	{
		count--;
		free(abonentList);
	}

	static int getCount()
	{
		return count;
	}

	void print()
	{
		for (int i = 0; i < abonentNum; i++)
		{
		printf("Name: %s, home num: %s, work num: %s, add info: %s\n",
			abonentList[i].name.c_str(), 
			abonentList[i].homePhone.c_str(), 
			abonentList[i].workPhone.c_str(), 
			abonentList[i].addInfo.c_str());
		}
	}

};

int PhoneBook::count = 0;

int main()
{
	PhoneBook pb1(1,"1");
	pb1.print();
	PhoneBook pb2(2,"11", "22");
	pb2.print();
	PhoneBook pb3(3, "33", "44", "55");
	pb3.print();
	PhoneBook pb4(4, "66", "77", "88", "99");
	pb4.print();

	printf("Count^ %d", PhoneBook::getCount());

	return 0;
}