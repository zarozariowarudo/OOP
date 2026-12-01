#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <fstream>
using namespace std;

#define FILEPATH "D:\\Programming\\cpp_project\\txtFiles\\"
#define FILENAME_PROD "products.txt"
#define FILENAME_NUM "nums.txt"

class shopping_list
{
private:
	//int numOfProd = 4;
	//char** arrProducts = (char**)malloc(sizeof(char*)*numOfProd);
	int numOfProd;
	char** arrProducts = nullptr;
public:
	void clear()
	{
		for (int i = 0; i < numOfProd; i++)
			free(arrProducts[i]);        
		free(arrProducts);                 
		arrProducts = nullptr;
		numOfProd = 0;
	}

	~shopping_list() { clear(); };

	void saveToFile(const char* path = FILEPATH FILENAME_PROD)
	{
		ofstream out(path, ios_base::out);

		for (int i = 0; i < numOfProd; i++)
		{
			out << arrProducts[i];
			if (i != numOfProd - 1) out << ":";
			else out << "|";
		}

		out.close();
		printf("\nSaved correctly!\n");
	}
	
	void readFromFile(const char* path = FILEPATH FILENAME_PROD)

	{
		ifstream file_in(path, ios_base::in);

		if (!file_in) return;
	
		int n = 0;
		char ch;
		while (file_in.get(ch)) if (ch == '|' || ch==':') n++;

		file_in.clear();
		file_in.seekg(0, ios_base::beg);

		if (n == 0) return;
	
		clear();
		numOfProd = n;
		arrProducts = (char**)malloc(sizeof(char*) * numOfProd);
		char buff_in[250];
		
		for (int i = 0; i < numOfProd; i++)
		{
			file_in.getline(buff_in, sizeof(buff_in), i < numOfProd - 1 ? ':' : '|');

			int len = strlen(buff_in) + 1;
			arrProducts[i] = (char*)malloc(len);
			strcpy_s(arrProducts[i], len, buff_in);
		}
		
		printf("\nReaded correctly\n");
	}

	void show()
	{
		for (int i = 0; i < numOfProd; i++)
		{
			printf("%d - %s\n", i, arrProducts[i]);
		}
	}

	void init()
	{
		clear();
		char input[50];
		printf("Enter num of products: ");
		scanf_s("%d", &numOfProd);

		arrProducts = (char**)malloc(sizeof(char*) * numOfProd);

		for (int i = 0; i < numOfProd; i++)
		{
			printf("Enter %d product:", i);
			scanf_s(" %49[^\n]", input, sizeof(input));
			int len = strlen(input) + 1;        
			arrProducts[i] = (char*)malloc(len);
			strcpy_s(arrProducts[i], len, input);
		}
		printf("\n");
	}
};

class number
{
private:
	int* arrn = nullptr;
	int size;
public:
	
	void clear()
	{
		if (arrn != nullptr)
		{
			free(arrn);
			arrn = nullptr;
			size = 0;
		}
	}

	~number() { clear(); };

	void init()
	{
		clear();
		printf("Enter amount of numbers: ");
		scanf_s("%d", &size);
		arrn = (int*)malloc(sizeof(int) * size);

		for (int i = 0; i < size; i++)
		{
			printf("Enter %d num : ", i + 1);
			scanf_s("%d", &arrn[i]);
		}
	}

	void show()
	{
		if (arrn == nullptr) return;

		for (int i = 0; i < size; i++)
		{
			printf("[%d] num - %d\n", i + 1, arrn[i]);
		}
		printf("\n");
	}

	void saveToFile(const char* path = FILEPATH FILENAME_NUM)
	{
		if (arrn == nullptr) return;

		ofstream out(path, ios_base::out);

		for (int i = 0; i < size; i++)
		{
			out << arrn[i];
			if (i != (size) - 1) out << ":";
			else out << "|";
		}

		out.close();
		printf("\nSaved correctly!\n");
	}
	
	void readFromFile(const char* path = FILEPATH FILENAME_NUM)
	{
		ifstream file_in(path, ios_base::in);

		if (!file_in) return;
	
		int n = 0;
		char ch;
		while (file_in.get(ch)) if (ch == ':' || ch=='|') (n)++;

		file_in.clear();
		file_in.seekg(0, ios_base::beg);

		if ((n) == 0) return;
	
		clear();
		size = n;
		arrn = (int*)malloc(sizeof(int) * (size));
		char buff_in[250];
		
		for (int i = 0; i < (size); i++)
		{
			file_in.getline(buff_in, sizeof(buff_in),
				i < (size) - 1 ? ':' : '|');
			
			arrn[i] = atoi(buff_in);
		}
		
		printf("\nReaded correctly\n");
	}
	
};

int main()
{
	shopping_list ls;
	ls.init();
	ls.show();
	ls.saveToFile();

	return 0;
}