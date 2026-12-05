#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <fstream>
using namespace std;

#define FILEPATH "D:\\Programming\\cpp_project\\txtFiles\\"
#define FILENAME "dot.txt"

#include <stdint.h>

#define BMASK(n) (1 << (n))

#define BTN0_MSK	BMASK(0)
#define BTN1_MSK	BMASK(1)
#define BTN2_MSK	BMASK(2)
#define BTN3_MSK	BMASK(3)

enum : uint8_t {
	ERR_NONE = 0,       // 0b00000000 FILE DIDNT OPEN
    ERR_1 = BMASK(0),   // 0b00000001 FILE FAILED
    ERR_2 = BMASK(1),   // 0b00000010 WRONG NUM OF DATA IN FILE
    ERR_3 = BMASK(2),   // 0b00000100
    ERR_4 = BMASK(3),   // 0b00001000
    ERR_5 = BMASK(4),   // 0b00010000
    ERR_6 = BMASK(5),   // 0b00100000
    ERR_7 = BMASK(6),   // 0b01000000
    ERR_8 = BMASK(7),   // 0b10000000
};

class Dot
{
private:
	enum { maxCoords = 3 };

	//int x = 0, y = 0, z = 0;

	int pos[maxCoords] = {};
	const char* names[maxCoords] = {"x", "y", "z"};

public:
	//void setX(int x) { this->x = x; };
	//void setY(int y) { this->y = y; };
	//void setZ(int z) { this->z = z; };

	enum class coords { x = 0, y = 1, z = 2 };

	void setCoord(coords c, int value)
	{
		pos[(int)c] = value;
	}

	void printFromKeyboard()
	{
		for (int i = 0; i < maxCoords; i++)
		{
			printf("Enter %s coord: ", names[i]);
			scanf_s("%d", &pos[i]);
		}
		printf("\n");
	}

	void print()
	{
		for (int i = 0; i < maxCoords; i++)
		{
			printf("%s - %d\n", names[i], pos[i]);
		}
		printf("\n");
	}

	uint8_t SaveToFile(const char* path = FILEPATH FILENAME)
	{
		uint8_t err = ERR_NONE;
		ofstream out(path, ios_base::out);

		if (!out.is_open()) err |= ERR_1;
		if (err) return err;
		
		for (int i = 0; i < maxCoords; i++)
		{
			out << pos[i] << ":";
		}

		if (out.fail()) err |= ERR_2;
		if (err) return err;

		out.close();
		return err;
	}

	uint8_t ReadFromFile(const char* path = FILEPATH FILENAME)
	{
		uint8_t err = ERR_NONE;
		ifstream in(path, ios_base::in);	
		if (!in.is_open()) err |= ERR_1;

		int count = 0;
		char ch;

		while (in.get(ch)) 
			if (ch == ':') count++;

		if (count < maxCoords) err |= ERR_3;

		in.clear();                  
		in.seekg(0, ios_base::beg);

		char buf[10];

		for (int i = 0; i < maxCoords && 
				in.getline(buf, sizeof(buf), ':'); i++)
			pos[i] = stoi(buf);

		return err;
	}
};

void printBinary(uint8_t x)
{
	for (int i = 7; i >= 0; i--)
		printf("%d", (x >> i) & 1);
	printf("\n");
}

int main()
{
	Dot d;

	uint8_t err = d.ReadFromFile();
	if (err) printBinary(err);

	d.setCoord(Dot::coords::x, 5);
	d.setCoord(Dot::coords::y, 5);
	d.setCoord(Dot::coords::z, 5);

	d.print();

	d.printFromKeyboard();

	d.print();

	err = d.SaveToFile();
	if (err) printBinary(err);
	
	return 0;
}