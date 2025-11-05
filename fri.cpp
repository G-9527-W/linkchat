#include <iostream>
#include "fri.h"
using namespace std;
void fri::update_v()
{
	//初始化
	ifstream ifs;
	ifs.open(m_user_ff);
	if (!ifs.is_open())
	{
		cout << "文件打开失败3" << endl;
		return;
	}
	f.clear();
	string ID;
	string f_name;
	while(ifs>>ID&&ifs>>f_name)
	{
		f.insert(make_pair(ID, f_name));
		f_list.push_back(ID);
		int i = 1;
		i++;
	}
	ifs.close();
	//初始化
	ifstream file;
	file.open(AMF, ios::in);
	if (!file.is_open())
	{
		cout << "文件打开失败" << endl;
		return;
	}

	string PASSWORD;
	string NAME;
	string CREAT_TIME;

	while (file >> ID && file >> PASSWORD && file >> NAME && file >> CREAT_TIME)
	{
		s_uid.insert(make_pair(ID, NAME));
	}
	file.close();
}
fri::fri(string id,string name)
{
	user_id = id;
	user_name = name;
	m_user_ff =  user_id + "_ff.txt";
	m_user_faf =  user_id + "_faf.txt";
	ofstream ofs;
	ofs.open(m_user_ff, ios::app);
	if (!ofs.is_open())
	{
		cout << "创建" << m_user_ff << "失败！" << endl;
	}
	ofs.close();
	ofs.clear();
	ofs.open(m_user_faf, ios::app);
	if (!ofs.is_open())
	{
		cout << "创建" << m_user_faf << "失败！" << endl;
	}
	ofs.close();
	update_v();
}
fri::fri()
{

}
void fri::add_friend_apply()
{
	cout << "请输入你要添加的好友ID（输入 quit 退出）" << endl;
	string fid;
	cin >> fid;
	if (fid == string("quit"))
	{
		system("pause");
		system("cls");
		return;
	}
	if (fid == user_id)
	{
		cout << "猜到你会这么做了，你想啥呢，不能添加自己为好友！" << endl;
		system("pause");
		system("cls");
		return;
	}
	auto it = s_uid.find(fid);
	if (it == s_uid.end())
	{
		cout << "未找到该用户" << endl;
		return;
	}

	string fuser_faf = fid + "_faf.txt";
	ofstream ofs;
	//信息格式为 user_id 0
	ofs.open(fuser_faf, ios::app);
	if (!ofs.is_open())
	{
		cout << "文件打开失败" << endl;
		return;
	}
	ofs << user_id << " " << "0" << endl;
	ofs.close();
	cout << "好友申请已发出，请等待对方验证" << endl;
	return;
}
void fri::handle_fa()
{
	ifstream _ifs;
	_ifs.open(m_user_faf, ios::in);
	if (!_ifs.is_open())
	{
		cout << "文件打开失败4" << endl;
		return;
	}
	string fid;
	string status;
	vector<pair<string, string>> hd; //存储好友申请及其状态
	while (_ifs >> fid && _ifs >> status)
	{
		if (f.find(fid) != f.end())
		{
			continue;
		}
		hd.push_back(make_pair(fid, status));
	}
	_ifs.close();
	if (hd.empty())
	{
		cout << "没有好友申请" << endl;
		return;
	}
	cout << "好友申请列表：" << endl;
	for (size_t i = 0; i < hd.size(); i++)
	{
		cout << i + 1 << ". " << hd[i].first << " - " << (hd[i].second == "0" ? "未处理" : (hd[i].second == "1" ? "已接受" : "已拒绝")) << endl;
	}
	cout << "请输入你要处理的好友申请编号（输入0返回）：" << endl;
	int choice;
	cin >> choice;
	if (choice == 0)
	{
		return;
	}
	if (choice < 1 || choice >(int)hd.size())
	{
		cout << "输入错误" << endl;
		return;
	}
	cout << "1.接受好友申请" << endl;
	cout << "2.拒绝好友申请" << endl;
	int action;
	cin >> action;
	if (action != 1 && action != 2)
	{
		cout << "输入错误" << endl;
		return;
	}
	hd[choice - 1].second = (action == 1) ? "1" : "2";
	ofstream ofs;
	ofs.open(m_user_faf, ios::app);
	if (!ofs.is_open())
	{
		cout << "文件打开失败" << endl;
		return;
	}
	for (const auto& entry : hd)
	{
		ofs << entry.first << " " << entry.second << endl;
	}
	ofs.close();
	cout << "好友申请处理完毕" << endl;
	if (action == 1)
	{
		//把自己添加到对方好友列表
		string fuser_ff = hd[choice - 1].first + "_ff.txt";
		ofstream ofs;
		ofs.open(fuser_ff, ios::app);
		if (!ofs.is_open())
		{
			cout << "文件打开失败" << endl;
			return;
		}
		ofs << user_id <<" "<<user_name<< endl;
		ofs.close();
		
		//把对方添加到自己好友列表
		ofstream ofs1;
		ofs1.open(m_user_ff, ios::app);
		if (!ofs1.is_open())
		{
			cout << "文件打开失败" << endl;
			return;
		}
		auto it = s_uid.find(hd[choice - 1].first);
		if (it == s_uid.end())
		{
			cout << "出错1" << endl;
			return;
		}
		ofs1 << hd[choice - 1].first <<" "<<it->second << endl;
		ofs1.close();
		
	}
	//添加到各个容器中
	return;
}
void fri::menu()
{
	while (true)
	{
		cout << "1.添加好友" << endl;
		cout << "2.查看好友列表" << endl;
		cout << "3.查看好友申请" << endl;
		cout << "0.返回上一级菜单" << endl;
		int choice = 0;
		
		while (true)
		{
			if (cin >> choice)
			{
				if (choice>=0&&choice<=3)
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

		if (choice == 0)
		{
			system("pause");
			system("cls");
			return;
		}
		if (choice == 1)
		{
			add_friend_apply();
		}
		if (choice == 2)
		{
			show_friend();
		}
		if (choice == 3)
		{
			handle_fa();
		}
		system("pause");
		system("cls");
	}
	
	
}
void fri::show_friend()
{
	auto it = f_list.begin();
	int i = 1;
	while (it != f_list.end())
	{
		auto itor = f.find(*it);
		if (itor == f.end())
		{
			cout << "出错1554" << endl;
			return;
		}
		cout << i << "." <<itor->second << endl;
		i++;
		it++;
	}
	cout << "请选择你想要交互的好友" << endl;
	int select = 0;
	while (true)
	{
		if (cin >> select)
		{
			if (select > i || select < 1)
			{
				cout << "输入错误，请输入有效值" << endl;
				continue;
			}
			else
			{
				break;
			}
		}
		else
		{
			cout << "输入错误，请输入有效值" << endl;
			continue;
		}
	}
	string  f_id = f_list[select-1];

	cout << "请输入你想要进行的互动选项" << endl;
	cout << "1.聊天" << endl;
	cout << "2.备注" << endl;
	cout << "3.删除好友" << endl;
	cout << "0.返回上一级菜单" << endl;
	int choice = 0;
	while (true)
	{
		if (cin >> choice)
		{
			if (choice > 3 || choice < 0)
			{
				cout << "输入错误，请重新输入有效值" << endl;
				continue;
			}
			else
			{
				break;
			}
		}
		else
		{
			cout << "输入错误，请重新输入有效值" << endl;
			continue;
		}
	}
	if (choice == 1||choice==2 )
	{
		//置顶
		string temp_id = f_list[select - 1];
		for (int j = select-1;j>0;j--)
		{
			f_list[j] = f_list[j - 1];
		}
		f_list[0] = temp_id;
	}
	if (choice == 1)
	{
		fri_chat(f_id);
		system("cls");
	}
	if (choice == 2)
	{
		change_name(f_id);
		system("cls");
	}
	if (choice == 3)
	{
		del_fri(select, f_id);
		system("cls");
	}
	if (choice == 0)
	{
		system("cls");
		return;
	}
	return;
}
void fri::fri_chat(string id)
{
	string temp_id1 = user_id + "->" + id;
	string temp_id2 = id + "->" + user_id;
	string chat_id;
	while (true)
	{
		string connect;
		system("cls");
		cout << "//输入 quit 退出聊天返回上一级菜单//" << endl;
		cout << "//请编辑内容并发送......//" << endl;
		ifstream ifs;
		ifs.open(AFC, ios::in);
		if (!ifs.is_open())
		{
			cout << "文件打开失败5" << endl;
			return;
		}
		vector<pair<string, string>> v_chat;
		string message;
		
		while (getline(ifs,message))
		{
			auto it = message.find(" ");
			if (it == string::npos)
			{
				cout << "出错9527" << endl;
				return;
			}
			chat_id = message.substr(0, it);
			connect = message.substr(it + 1);
			if (chat_id == temp_id1 || chat_id == temp_id2)
			{
				pair<string, string> p;
				p.first = chat_id;
				p.second = connect;
				v_chat.push_back(p);
			}

		}
		for (auto it = v_chat.begin();it != v_chat.end();it++)
		{
			pair<string, string> p;
			p = *it;
			cout << p.first << " " << p.second << endl;
		}
		ifs.close();
		ofstream ofs;
		ofs.open(AFC, ios::app);
		if (!ofs.is_open())
		{
			cout << "文件打开失败" << endl;
			return;
		}
		string sentence;
		string temp = user_id + "->" + id;
		if (cin.peek() == '\n')
		{
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}
		getline(cin, sentence);
		if (sentence == "quit")
		{
			cout << "退出成功" << endl;
			break;
		}
		
		string temp_time = get_time();
		string line2 = "|" + temp_time + "|" + sentence;
		ofs << temp << " " << line2 << endl;
		ofs.close();
	}
}
string fri::get_time()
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
void fri::change_name(string id)
{
	cout << "请输入你想要修改的备注（输入 quit 退出）" << endl;
	string temp_name;
	while (true)
	{
		if (cin.peek() == '\n')
		{
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}
		getline(cin, temp_name);
		if (temp_name == "quit")
		{
			cout << "退出成功" << endl;
			system("pause");
			system("cls");
			return;
		}
		auto its = temp_name.find(" ");
		if (its != string::npos)
		{
			cout << "备注不可以包括空格,请重新输入" << endl;
		}
		else
		{
			break;
		}
	}
	auto it = f.find(id);
	if (it == f.end())
	{
		cout << "出错1" << endl;
		return;
	}
	it->second = temp_name;
	cout << "备注修改成，现在备注为--" << temp_name << endl;
	//会在析构函数中将其覆盖写入
}
void fri::del_fri(int select,string id)
{
	cout << "你确定要删除该好友吗" << endl;
	cout << "1.是" << endl;
	cout << "2.否" << endl;
	int choice = 0;
	while (true)
	{
		if (cin >> choice)
		{
			if (choice != 1 && choice != 2)
			{
				cout << "输入失败，请输入有效值" << endl;
				continue;
			}
			else
			{
				break;
			}
		}
		else
		{
			cout << "输入失败，请输入有效值" << endl;
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			continue;
		}
	}
	if (choice == 1)
	{
		auto it = f.find(id);
		if (it == f.end())
		{
			cout << "出错4236" << endl;
			return;
		}
		f.erase(it);
		f_list.erase(f_list.begin() + select - 1);
		
		cout << "删除成功" << endl;
	}
	if (choice == 2)
	{
		cout << "退出成功" << endl;
		system("pause");
		system("cls");
		return;
	}
}
fri::~fri()
{
	//覆盖式写入文件，让下次列表有序
	ofstream ofs;
	ofs.open(m_user_ff,ios::out);
	if (!ofs.is_open())
	{
		cout << "文件打开失败" << endl;
		return;
	}
	auto it = f_list.begin();
	while (it != f_list.end())
	{
		auto its = f.find(*it);
		if (its == f.end())
		{
			cout << "出错7887" << endl;
			return;
		}
		ofs << *it << " " << its->second << endl;
		it++;
	}
}