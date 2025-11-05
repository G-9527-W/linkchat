#pragma once
#include <iostream>
#include "base.h"
#include <map>
#include "fri.h"

class manager :public base
{
public:
	manager(string id, string name, string password);
	manager();
	void menu();
	map<string, string> all_mg_p;
	map<string, string> all_mg_n;
	void login();
	void reg();
	void update_v();
	string get_time();
	fri f;
	~manager();
};

