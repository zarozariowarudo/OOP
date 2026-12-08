#include <stdio.h>
#include <string>

class Student
{
private:
	char name[50];
	char surname[50];
	char birthDate[11];
	int phone;
	char city[50];
	char country[50];

public:
	void Init()
	{
		printf("Enter name: ");
		scanf_s("%s", name, sizeof(name));
		printf("Enter surname: ");
		scanf_s("%s", surname, sizeof(surname));
		printf("Enter birthDate (d:mn:yr): ");
		scanf_s("%s", birthDate, sizeof(birthDate));
		printf("Enter phone: ");
		scanf_s("%d", &phone);
		printf("Enter city: ");
		scanf_s("%s", city, sizeof(city));
		printf("Enter country: ");
		scanf_s("%s", country, sizeof(country));
	}

	void Print()
	{
		printf("Name : %s\n", name);
		printf("Surname : %s\n", surname);
		printf("Birthday : %s\n", birthDate);
		printf("Phone : %d\n", phone);
		printf("City : %s\n", city);
		printf("Country : %s\n", country);
	}

	char* getName() { return name; };
	char* getSurname() { return surname; };
	char* getBirtday() { return birthDate; };
	int* getPhone() { return &phone; };
	char* getCity() { return city; };
	char* getCountry() { return country; };

	void setName(const char* name) { strcpy(this->name, name); };
	void setSurname(const char* surname) { strcpy(this->surname, surname); };
	void setBirthday(const char* birthDate) { strcpy(this->birthDate, birthDate); };
	void setPhone(int phone) { this->phone = phone; };
	void setCity(const char* city) { strcpy(this->city, city); };
	void setCountry(const char* country) { strcpy(this->country, country); };
};