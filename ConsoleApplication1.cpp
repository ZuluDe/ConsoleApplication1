#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable : 4996)



#include <iostream>
#include <cstring>
#include <cstdlib>  
#include <ctime> 
#include <windows.h>



using namespace std;


class CStr
{
	char* string;

	char* generate(int length, const char* alphabet = "abcdefghijklmnopqrstuvwxyz") // 1. private-метод для генерации случайной строки заданной длины 
	{

		if (length > 20) length = 20;
		if (length <= 0) length = 1;

		char* str = new char[length + 1];
		size_t len = strlen(alphabet);
		for (int i = 0; i < length; i++)
			str[i] = alphabet[rand() % len];
		str[length] = '\0';
		return str;
	}

public:
	CStr() // 2. случайную строку случайной длины (от 1 до 20 символов)
	{
		int rand_int = rand() % 21;
		string = generate(rand_int);
	}
	CStr(const char* str) // 3. конструктор с параметром «строка»
	{
		string = new char[strlen(str) + 1];
		strcpy(string, str);
	}
	CStr(int length) // 4. генерации случайной строки заданной длины 
	{
		string = generate(length);
	}
	CStr(const CStr& obj) // 5. конструктор копий
	{
		string = new char[strlen(obj.string) + 1];
		strcpy(string, obj.string);
	}
	~CStr() // 6. деструктор
	{
		delete[] string;
	}
	CStr& operator=(const CStr& obj) // 7. оператор присваивания объекта СStr
	{
		if (this != &obj) // указатель на текущий объект, для которого вызван метод 
		{
			delete[] string;
			string = new char[strlen(obj.string) + 1];
			strcpy(string, obj.string);
		}
		return*this;
	}
	CStr& operator=(const char* str) // 8. оператор присваивания строки (const char *)
	{
		delete[] string;
		string = new char[strlen(str) + 1];
		strcpy(string, str);

		return*this;
	}
	CStr operator+(const CStr& obj) // 9. операторы конкатенации строк двух объектов CStr 
	{
		CStr answer;
		answer.string = new char[strlen(obj.string) + strlen(string) + 1];
		strcpy(answer.string, string);
		strcat(answer.string, obj.string);

		return answer;

	}

	CStr& operator+=(const CStr& obj)
	{
		char* tmp = string;
		string = new char[strlen(tmp) + strlen(obj.string) + 1];
		strcpy(string, tmp);
		strcat(string, obj.string);
		delete[] tmp;

		return*this;
	}
	bool operator>(const CStr& obj) // 10. ператор сравнения 
	{
		return strcmp(string, obj.string) > 0;
	}
	char& operator[](int index) // 11. оператор индексации 
	{
		return string[index];
	}
	int get_length() // 12. метод, возвращающий длину строки
	{
		return strlen(string);
	}
	friend ostream& operator<<(ostream& stream, const CStr& obj) // friend-оператор вывода в поток <<.  возвращает ссылку на поток для цепочек
	{
		stream << obj.string;
		return stream;
	}
	friend istream& operator>>(istream& stream, CStr& obj)
	{
		char buf[500];
		stream >> buf;

		delete[] obj.string;
		obj.string = new char[strlen(buf) + 1];
		strcpy(obj.string, buf);

		return stream;
	}
};

class CStrArray
{
	CStr** arr;
	int capacity, size;
public:
	CStrArray(int cap) // 1. создает исходный массив NULL-указателей
	{
		capacity = cap;
		size = 0;
		arr = new CStr * [cap]();
	}
	CStrArray& operator+=(CStr* obj) // 2. оператор += с параметром CStr* для добавления элемента к массиву
	{
		if (size < capacity)
			arr[size++] = obj;
		return*this;
	}
	~CStrArray() // 3. деструктор
	{
		delete[] arr;
	}
	const CStr* operator[](int index) // 4. возвращает указатель на объект CStr
	{
		if (index >= 0 && index < size)
			return arr[index];
		else
			return nullptr;
	}
	void sort_by_content() // 5. сортировка пузырьком
	{
		for (int i = 0; i < size - 1; i++)
			for (int j = 0; j < size - i - 1; j++)
				if (*arr[j] > *arr[j + 1])
				{
					CStr* tmp = arr[j];
					arr[j] = arr[j + 1];
					arr[j + 1] = tmp;
				}
	}
	void sort_by_length() // 6. сортировка по длинне пузырьком
	{
		for (int i = 0; i < size - 1; i++)
			for (int j = 0; j < size - i - 1; j++)
				if ((*arr[j]).get_length() > (*arr[j + 1]).get_length())
				{
					CStr* tmp = arr[j];
					arr[j] = arr[j + 1];
					arr[j + 1] = tmp;
				}
	}
	bool check_sort() // 7. проверка упорядоченности массива по содержимому строк
	{
		for (int i = 0; i < size - 1; i++)
			if (*arr[i] > *arr[i + 1])
				return false;
		return true;
	}
	friend ostream& operator<<(ostream& stream, const CStrArray& obj) // 8. •	оператор вывода в поток <<.
	{
		for (int i = 0; i < obj.size; i++)
			stream << *obj.arr[i] << endl;
		return stream;
	}
};

int main() {
	setlocale(LC_ALL, "Russian");
	srand((unsigned int)time(NULL));

	CStrArray arr(5);
	CStr* string1 = new CStr("AAAAA");
	CStr* string4 = new CStr("BBB");
	CStr* string2 = new CStr("CCCCCCC");
	CStr* string3 = new CStr("DD");

	arr += string1;
	arr += string2;
	arr += string3;
	arr += string4;

	cout << "Исходный массив:" << endl;
	cout << arr;

	arr.sort_by_content();
	cout << "Сортировка по значениям:" << endl;
	cout << arr;

	if (arr.check_sort())
		cout << "Массив отсортирован" << endl;
	else
		cout << "Массив не отсортирован" << endl;

	arr.sort_by_length();

	cout << "Сортирован по длинам:" << endl;
	cout << arr;

	delete string1;
	delete string2;
	delete string3;
	delete string4;

	return 0;
}
