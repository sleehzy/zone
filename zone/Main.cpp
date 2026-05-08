#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <Windows.h>
#include <memory>

// ошибка

int* f0()
{
	int q = 100;
	return &q;
}

class Test
{
public:
	Test() { std::cout << id << " Я родился\n"; };
	Test(int id) { this->id = id; std::cout << id << " Я родился\n"; };
	~Test() { std::cout << id << " Я умер\n"; };
	void Hello() { std::cout << id << "Привет\n"; };
	
	int id = -1;
	
};

void f1()
{
	Test t;
	t.Hello();
}

Test& GetStorage()
{
	static Test storage;
	return storage;

}

std::vector<Test*>& GetVectorStorage()
{
	static std::vector<Test*> storage;
	return storage;

}

void AddObj(int id)
{
	GetVectorStorage().push_back(new Test(id));
}


void DelObj(int index)
{
	auto& storage = GetVectorStorage();
	delete storage.at(index);
	storage.erase(storage.begin() + index);
}

std::vector<std::unique_ptr<Test>>& GetSmartVector()
{
	static std::vector<std::unique_ptr<Test>> SmartStorage;

	return SmartStorage;
}

void SmartAddObj(int id)
{
	GetSmartVector().push_back(std::make_unique<Test>(id));

}

void SmartDelObj(int index)
{
	auto& SmartStorage = GetSmartVector();
	SmartStorage.erase(SmartStorage.begin() + index);
	//GetSmartVector().erase(GetSmartVector().begin() + index);

}

int main()
{

	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	SmartAddObj(1);
	SmartAddObj(2);
	SmartDelObj(1);
	SmartDelObj(0);



	/*AddObj(1);
	AddObj(2);
	AddObj(3);
	AddObj(4);
	delete GetVectorStorage().at(3);*/

	/*GetStorage();


	Test& a = GetStorage();
	
	Test& b = GetStorage();*/

	/*myPtr.get()->Hello();
	{
		int a = 10;
	}

	int* ptr = new int;
	*ptr = 10;

	delete ptr;*/

	


	return 0;
}