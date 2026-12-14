#include <iostream>
#include <windows.h>

using namespace std;

void gotoxy(int x, int y)
{
    COORD c = { x, y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

class Rect
{
private:
    int* x;
    int* y;
    int* width;
    int* height;
    char* symbol;

    void Init(const int& x = 10, const int& y = 10, 
                const char symbol = '*')
    {
        this->x = (int*)malloc(sizeof(int));
        this->y = (int*)malloc(sizeof(int));
        this->width = (int*)malloc(sizeof(int));
        this->height = (int*)malloc(sizeof(int));
        this->symbol = (char*)malloc(sizeof(char));

        *this->x = x;
        *this->y = y;
        *this->symbol = symbol;
        *this->width = 0;
        *this->height = 0;
    }

public:
    Rect()
    {
        Init();
    }
    Rect(const int& size)
    {
        Init();
        setSize(size, size);
    }
    Rect(const int& width, const int& height)
    {
        Init();
        setSize(width, height);
    }
    ~Rect()
    {
        free(x);
        free(y);
        free(width);
        free(height);
        free(symbol);
    }

    Rect(const Rect&) = delete;
	Rect& operator=(const Rect&) = delete;

    void setSize(const int& width, const int& height)
    {
        if (width < 0 || height < 0) return;

        *this->width = width;
        *this->height = height;
    }

    void setXY(const int& x, const int& y)
    {
        if (x < 0 || y < 0) return;

        *this->x = x;
        *this->y = y;
    }

    void setSymbol(const char symbol)
    {
        *this->symbol = symbol;
    }

    void print()
    {
        for (int j = 0; j < *height; j++)
        {
            gotoxy(*x, *y + j);

            for (int i = 0; i < *width; i++)
            {
                cout << *symbol;
            }
        }
    }
};

int main()
{
    Rect r(10, 4);
    r.setXY(10, 10);
    r.setSize(10, 5);
    r.print();

    return 0;
}

