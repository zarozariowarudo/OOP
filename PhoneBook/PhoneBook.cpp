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

	int abonentNum;
	abonent* abonentList;

	static int count;
public:
	PhoneBook() 
	{
		count++;
	}
	~PhoneBook()
	{
		count--;
		free(abonentList);
	}

	void Init(int size)
	{
		if (size <= 0) return;

		this->abonentNum = size;
		this->abonentList = (abonent*)malloc(sizeof(abonent) * abonentNum);

		for (int i = 0; i < abonentNum; i++)
		{
			printf("Enter name:");
			scanf_s("%s", abonentList[i].name);
			printf("Enter homePhone:");
			scanf_s("%s", abonentList[i].homePhone);
			printf("Enter workPhone:");
			scanf_s("%s", abonentList[i].workPhone);
			printf("Enter addInfo:");
			scanf_s("%s", abonentList[i].addInfo);
		}
	}

	void addAbonent(abonent& a)
	{
		abonentNum++;
		abonentList = (abonent*)realloc(abonentList, 
						sizeof(abonent) * (abonentNum));

		abonentList[abonentNum - 1] = a;
	}

	void deleteLast()
	{
		abonentNum--;
		abonent* tmp = (abonent*)malloc(sizeof(abonent) * abonentNum);
		if (!tmp) return;
		for (int i = 0; i < abonentNum; i++)
			tmp[i] = abonentList[i];
		free(abonentList);
		abonentList = tmp;
	}

	void searchByName(string name)
	{
		for (int i = 0; i < abonentNum; i++)
		{
			if (abonentList[i].name == name)
			{
				printf("Name: %s, home num: %s, work num: %s, add info: %s\n",
					abonentList[i].name.c_str(), 
					abonentList[i].homePhone.c_str(), 
					abonentList[i].workPhone.c_str(), 
					abonentList[i].addInfo.c_str());
				return;
			}
		}
		printf("Not found");
	}

	void searchByPhone(string workPhone)
	{
		for (int i = 0; i < abonentNum; i++)
		{
			if (abonentList[i].workPhone == workPhone)
			{
				printf("Name: %s, home num: %s, work num: %s, add info: %s\n",
					abonentList[i].name.c_str(), 
					abonentList[i].homePhone.c_str(), 
					abonentList[i].workPhone.c_str(), 
					abonentList[i].addInfo.c_str());
				return;
			}
		}
		printf("Not found");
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