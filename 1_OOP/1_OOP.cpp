#include <iostream>
using namespace std;

class Player
{
private:
	string name;
	short age;
	int games = 0;
	int goals = 0;

public:
	void PrintPlayer()
	{
		cout << "Name : " << name << endl;
		cout << "Age : " << name << endl;
		cout << "Games : " << games << endl;
		cout << "Goals : " << goals << endl;
	}

	void InitPlayer()
	{
		cout << "Enter name : "; cin >> name;
		cout << "Enter age : "; cin >> age;
	}

	void AddGame(int goals = 0)
	{
		games++;
		if (goals < 0) return;
		this->goals += goals;
	}
};

int main()
{
	Player player;

	player.InitPlayer();
	player.PrintPlayer();
	
}