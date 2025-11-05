#include "manager.h"
#include <iostream>
#include <fstream>
#include <ctime>
#include <cstdlib>
#include <limits>
#include <vector>
#include <string>
#include <sstream>
#include "pub.h"
using namespace std;
void manager::update_v()
{
	all_mg_p.clear();
	all_mg_n.clear();
	ifstream ifs;
	ifs.open(AMF, ios::in);
	if (!ifs.is_open())
	{
		cout << "文件打开失败1" << endl;
		return;
	}
	string ID;
	string PASSWORD;
	string NAME;
	string CREAT_TIME;
	//初始化all_mg_p容器
	while (ifs >> ID && ifs >> PASSWORD && ifs >> NAME && ifs >> CREAT_TIME)
	{
		all_mg_p.insert(make_pair(ID, PASSWORD));
		all_mg_n.insert(make_pair(ID, NAME));
	}
	ifs.close();
}
manager::manager()
{
	update_v();
}
manager::manager(string id, string name, string password)
{
	this->m_id = id;
	this->m_name = name;
	this->m_password = password;
	update_v();
	this->f = fri(id, name);
}
void manager::login()
{
	string id;
	string password;
	cout << "请输入你的ID" << endl;
	cin >> id;
	cout << "请输入你的密码" << endl;
	cin >> password;
	auto it = all_mg_p.find(id);
	if (it != all_mg_p.end())
	{
		string temp_pawd = it->second;
		if (temp_pawd == password)
		{
			system("cls");
			auto its = all_mg_n.find(id);
			if (its != all_mg_n.end())
			{
				manager temp_mp(id, its->second, password);
				mp = temp_mp;
				mp.menu();
			}
			
		}
		else
		{
			cout << "登录失败，请检查账号密码是否正确" << endl;
			
		}
	}
	else
	{
		cout << "该账号不存在" << endl;
	}
	
	return;
}
void manager::menu()
{
	while (true)
	{
		cout << "欢迎用户" << this->m_id << "-" << this->m_name << "使用LinkChat" << endl;
		cout << "1.好友" << endl;
		cout << "2.群聊" << endl;
		cout << "0.退出LinkChat" << endl;
		int choice = 0;
		while (true)
		{
			if (cin >> choice)
			{
				if (choice == 1 || choice == 0||choice==2)
				{
					break;
				}
				else
				{
					cout << "请输入有效数字" << endl;
					continue;
				}
			}
			else
			{
				cout << "请输入有效数字" << endl;
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				continue;
			}
		}

		system("cls");
		if (choice == 1)
		{
			f.menu();
		}
		if (choice == 2)
		{
			cout << "该功能还未实现" << endl;
			exit(0);
		}
		if (choice == 0)
		{
			cout << "退出成功，期待下次见面" << endl;
			exit(0);
		}
		
	}
	
	

}
void manager::reg()
{
	cout << "是否注册账号" << endl;
	cout << "1.是" << endl;
	cout << "2.否" << endl;
	int choice = 0;
	while (!(cin >> choice))
	{
		cout << "输入失败，请输入有效值" << endl;
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}
	string ID;
	string name;
	if (choice == 1)
	{
		
		while(true)
		{
			srand(time(0));
			int temp_id = 10000 + rand() % 90000;
			ID = to_string(temp_id);
			auto it = all_mg_p.find(ID);
			if (it == all_mg_p.end())
			{
				break;
			}
		}
		cout << "注册成功，你的ID为——" << ID << endl;
	}
	cout << "请输入你的昵称" << endl;

	while (true)
	{
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		getline(cin, name);
		auto its = name.find(" ");
		if (its != string::npos)
		{
			cout << "昵称不可以包括空格,请重新输入" << endl;
		}
		else
		{
			break;
		}
	}
	
	string password;
	string f_password;
	while (true)
	{
		cout << "请输入密码" << endl;
		getline(cin, password);
		cout << "请再次确认密码" << endl;
		getline(cin, f_password);
		
		if(password!=f_password)
		{
			cout << "密码错误，请重新输入" << endl;
			continue;
		}
		auto it1 = password.find(" ");
		if (it1 != string::npos)
		{
			cout << "密码不可以包括空格,请重新输入" << endl;
			continue;
		}
		else
		{
			break;
		}
	}
	m_creat_time = get_time();
	ofstream ofs;
	ofs.open(AMF, ios::app);
	if (!ofs.is_open())
	{
		cout << "文件打开失败2" << endl;
		return;
	}
	ofs << ID << " " << password << " " << name << " " << m_creat_time << endl;
	cout << "注册成功" << endl;
	system("pause");
	system("cls");

	all_mg_p.insert(make_pair(ID, password));
	all_mg_n.insert(make_pair(ID, name));
	manager temp_mp(ID, name, password);
	mp = temp_mp;
	mp.menu();
	return;
}
string manager::get_time()
{

	time_t nowTimestamp = time(nullptr);
	struct tm localTime;
	errno_t err = localtime_s(&localTime, &nowTimestamp);
	if (err != 0) {
		return "获取时间失败";
	}

	char timeBuf[20];
	strftime(timeBuf, sizeof(timeBuf), "%Y-%m-%d_%H:%M:%S", &localTime);
	return string(timeBuf);
}
manager::~manager()
{

}