#include<iostream>
#include<thread>
#include<mutex>
#include<Windows.h>
#include<fstream>
#include<string>
using namespace std;

class Student
{
private:
	string name;
	string surname;
	int age;
	string study;
	double average;
public:
	Student() { age = 0, average = 0; }
	Student(string n, string sur, int a, string s, double av)
	{
		name = n;
		surname = sur;
		age = a;
		study = s;
		average = av;
	}

	string GetName()
	{
		return name;
	}
	void SetName(string n)
	{
		name = n;
	}


	string GetSurname()
	{
		return surname;
	}
	void SetSurname(string sur)
	{
		surname = sur;
	}


	int GetAge()
	{
		return age;
	}
	void SetAge(int a)
	{
		age = a;
	}


	string GetStudy()
	{
		return study;
	}
	void SetStudy(string s)
	{
		study = s;
	}


	double GetAverage()
	{
		return average;
	}
	void SetAverage(double a)
	{
		average = a;
	}


	void Input()
	{
		cin >> name;
		cin >> surname;
		cin >> age;
		cin >> study;
		cin >> average;
	}


	void Print()
	{
		cout << "Name: " << name << endl;
		cout << "Surname: " << surname << endl;
		cout << "Age: " << age << endl;
		cout << "Study: " << study << endl;
		cout << "Average: " << average << endl;
	}
};

mutex m;
void Write()
{
	m.lock();

	ofstream file("student.txt");
	if (!file.is_open())
	{
		cout << "Ошибка открытия файла для записи\n";
		m.unlock();
		return;
	}

	Student st;
	cout << "Enter:\n";
	st.Input();

	file << st.GetName() << endl;
	file << st.GetSurname() << endl;
	file << st.GetAge() << endl;
	file << st.GetStudy() << endl;
	file << st.GetAverage() << endl;

	file.close();
	m.unlock();
}
void Read()
{
	m.lock();

	ifstream file("student.txt");
	if (!file.is_open())
	{
		cout << "Ошибка открытия файла для чтения\n";
		m.unlock();
		return;
	}

	Student st;
	string temp;
	int age;
	double avg;

	file >> temp;
	st.SetName(temp);

	file >> temp;
	st.SetSurname(temp);

	file >> age;
	st.SetAge(age);

	file >> temp;
	st.SetStudy(temp);

	file >> avg;
	st.SetAverage(avg);

	cout << "\nfrom file:\n";
	st.Print();

	file.close();
	m.unlock();
}


int main()
{
	setlocale(0, "ru");
	Write();
	Read();
}