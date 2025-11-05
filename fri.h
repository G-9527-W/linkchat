#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "pub.h"
#include <set>
#include <map>
#include <unordered_map>
#include <sstream>
using namespace std;
class fri
{
public:
	fri();
	fri(string id,string name);
	string user_id;
	string user_name;
	vector<string> f_list;//用来显示列表的
	unordered_map<string, string> f;//用来存储自己好友的
	map<string, string> s_uid;
	void add_friend_apply();
	void handle_fa();
	void show_friend();
	void fri_chat(string id);
	
	string m_user_ff;//好友列表文件
	string m_user_faf;//存储他人的好友申请
	void update_v();
	string get_time();
	void change_name(string id);
	void del_fri(int select,string id);
	void menu();
	~fri();
};