#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <ctime>
using namespace std;
class base
{
public:
	string m_password;
	string m_id;
	string m_name;
	string m_creat_time;
	virtual void menu()
	{

	}
	virtual ~base()
	{

	}
};