#include <stdlib.h>
#include <stdio.h>
#include <cstring>
#include <stdint.h>
#include <stdbool.h>

#define BMASK(n) (1 << (n))

#define BTN0_MSK	BMASK(0)
#define BTN1_MSK	BMASK(1)
#define BTN2_MSK	BMASK(2)
#define BTN3_MSK	BMASK(3)

enum : uint8_t {
	ERR_NONE = 0,
	ERR_1 = BMASK(0),   // 0b01
	ERR_2 = BMASK(1),   // 0b10
};

class Student
{
private:
	char* name;
	enum { msize = 3 };
	int marks[msize];

public:
	~Student()
	{
		free(name);
	}

	void setName(const char* name)
	{
		strcpy_s(this->name, sizeof(this->name), name);
	}

	uint8_t setMark(int& mark, int& idx)
	{
		uint8_t err = ERR_NONE;
		if (mark < 0 || mark > 12) err |= ERR_1;		//mark ERR
		if (idx > msize - 1 || idx < 0) err |= ERR_2;	//idx ERR

		if (err) return err;
		
		marks[idx] = mark;
		return ERR_NONE;
	}

	void InputFromKeyboard()
	{
		printf("Enter name : ");
		scanf("%s", this->name);

		for (int i = 0; i < msize; i++)
		{
			scanf("%d", marks[i]);
		}
	}

	void print()
	{
		printf("Name : %s", name);

		for (int i = 0; i < msize; i++)
			printf("Mark %d : %d", i, marks[i]);
	}

	const char* getName()
	{
		if (name) return name;
		else return "Undefined";
	}

	int getMark(int& idx)
	{
		if (idx > msize - 1 || idx < 0) return;
		return marks[idx];
	}

	float getAverage()
	{
		float sum = 0;
		for (int i = 0; i < msize; i++)
			sum += marks[i];
		return (float)sum / msize;
	}

};

int main()
{
	Student st;
	printf("St1's name is : %s", st.getName());

	return 0;
}