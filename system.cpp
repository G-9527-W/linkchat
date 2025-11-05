#include <iostream>
#include "base.h"
#include "fri.h"
#include "manager.h"
#include <fstream>
#include <string>
#include <vector>
#include <istream>
#include <cstdlib>
#include "pub.h"
using namespace std;
manager mp;
void system_menu()
{
	while (true)
	{
		cout << "欢迎使用LinkChat" << endl;
		cout << "1.登录账号" << endl;
		cout << "2.注册账号" << endl;
		cout << "0.退出系统" << endl;
		int choice;
		while (!(cin >> choice))
		{
			cout << "输入失败，请输入有效值" << endl;
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}
		if (choice == 1)
		{
			
			mp.login();
			
		}

		else if (choice == 2)
		{
			mp.reg();
		}
		else if (choice == 0)
		{
			
			cout << "退出成功，期待下次见面" << endl;
			exit(0);
		}
		else
		{
			cout << "输入错误，请输入有效值" << endl;
		}
	
		system("pause");
		system("cls");
	}
	
		
	
		
}
int main()
{
	
	system_menu();
	return 0;
}
