//函数实现
#include"Expression.h"
#include<iostream>
#include<vector>
#include<stack>
#include<cctype>  //isalnum函数判断字符是否为数字
#include<string>  //stoic函数将字符转为数字
using namespace std;
//比较运算符的优先级
//const string& op：传入运算符
int precedence(const string& op)
{
	//运算符为 + 或 - 号返回1
	if (op == "+" || op == "-")
	{
		return 1;
	}
	//运算符为 * 或 / 号返回2
	if (op == "*" || op == "/")
	{
		return 2;
	}
	//其他字符返回0
	return 0;
}
//将中缀表达式转化为后缀表达式
//vector<string>& infix：传入中缀表达式
vector<string> InfixtoPostfix(vector<string>& infix)
{
	//栈
	stack<string> st;
	//后缀表达式
	vector<string> Postfix;
	//遍历表达式
	for (const string& element : infix)
	{
		//如果扫描到数字，加入到后缀表达式
		if (isalnum(element[0]))
		{
			Postfix.push_back(element);
		}
		//如果扫描到左括号，直接进栈， 直到扫描到“）”，
		else if (element == "(")
		{
			st.push(element);
		}
		//如果扫描到右括号，从栈顶依次弹出元素，直到找到“（”
		else if (element == ")")
		{
			while (!st.empty() && st.top() != "(")
			{
				Postfix.push_back(st.top());
				st.pop();
			}
			// 仅当栈非空且找到左括号时才弹出（避免括号不匹配时的无效操作）
			if (!st.empty() && st.top() == "(")
			{
				st.pop();
			}
		}
		//如果扫描到+ - * /    若栈顶元素优先级 >= 扫描到的元素   将栈顶元素出栈，放入后缀表达式中
		//                     若栈顶元素优先级 <  扫描到的元素   将扫描到的元素进栈
		//                     若在循环弹出过程中，如果遇到“（”直接停止，扫描到的元素直接进栈
		else
		{
			//一直循环弹出直到栈顶元素优先级 < 扫描到的元素
			while (!st.empty() && precedence(st.top()) >= precedence(element))
			{
				Postfix.push_back(st.top());
				st.pop();
			}
			st.push(element);
		}
	}
	//当中缀表达式遍历完成后，将栈中的元素依次出栈放入后缀表达式中
	while (!st.empty())
	{
		Postfix.push_back(st.top());
		st.pop();
	}
	//返回后缀表达式
	return Postfix;
}
//后缀表达式转化为中缀表达式
//vector<string>& postfix：传入后缀表达式
vector<string> PostfixtoInfix(vector<string>& postfix)
{
	//初始化栈
	stack<vector<string>> st;
	//遍历后缀表达式
	for (const string& element : postfix)
	{
		//字符为数字时，直接进栈
		if (isalnum(element[0]))
		{
			st.push({ element });
		}
		//字符为运算符时，将数字出栈
		else if (element.size() == 1 && (element == "+" || element == "-" || element == "*" || element == "/"))
		{
			//栈元素不足2个时直接提示错误并返回空字符串
			if (st.size() < 2)
			{
				cout << "该中缀表达式不合法：操作数不足" << endl;
				return {};
			}
			//先出栈作为右操作数，后出栈作为左操作数，拼接（ s1 op s2 )
			vector<string> s2 = st.top();
			st.pop();
			vector<string> s1 = st.top();
			st.pop();
			//拼接成 ( s1 op s2 ) 的vector形式
			vector<string> s3;
			//左括号
			s3.push_back("(");
			//把左操作数 s1 中的所有元素，完整地加到 s3 的末尾
			s3.insert(s3.end(), s1.begin(), s1.end());
			//运算符
			s3.push_back(element);
			//把右操作数 s2 中的所有元素，完整地加到 s2 的末尾
			s3.insert(s3.end(), s2.begin(), s2.end());
			//右括号
			s3.push_back(")");
			//将拼接完成的字符串入栈
			st.push(s3);
		}
		//包含非法字符
		else
		{
			cout << "包含非法字符：" << element << endl;
			return {};
		}
	}
	//栈中元素不为1时
	if (st.size() != 1)
	{
		cout << "该中缀表达式不合法" << endl;
		return {};
	}
	//返回后缀表达式
	return st.top();
}
//计算两个数的运算结果
//int num1, int num2：传入数字  char op：传入运算符
int Calculate(int num1, int num2, char op)
{
	//利用switch语句，进行计算
	switch (op)
	{
	case '+':
		return num1 + num2;
	case '-':
		return num1 - num2;
	case '*':
		return num1 * num2;
	case '/':
		//除数为0时
		if (num2 == 0)
		{
			cout << "除数不能为0" << endl;
			return -1;
		}
		return num1 / num2;
		//运算符为其他字符时
	default:
		cout << "无效运算符" << endl;
		return 0;
	}
}
//后缀表达式求值
//vector<string> postfix：传入后缀表达式
int Evalpostfix(vector<string> postfix)
{
	//栈
	stack<int> st;
	//遍历后缀表达式
	for (const string& element : postfix)
	{
		//判断字符是否为数字，是数字入栈
		if (isalnum(element[0]))
		{
			//stoic函数将字符转为数字
			st.push(stoi(element));
		}
		//字符为运算符时
		else if (element == "+" || element == "-" || element == "*" || element == "/")
		{
			//栈大小不足时直接提示错误，返回-1
			if (st.size() < 2)
			{
				cout << "表达式不合法：操作数不足" << endl;
				return -1;
			}
			//将数字出栈，先出栈作为右操作数，后出栈作为左操作数，计算完后再入栈
			int num2 = st.top();
			st.pop();
			int num1 = st.top();
			st.pop();
			st.push(Calculate(num1, num2, element[0]));
		}
	}
	if (st.size() != 1)
	{
		cout << "表达式不合法" << endl;
		return -1;
	}
	return st.top();
}
// 辅助函数：打印vector<string>  
//const vector<string>& vec ：传入表达式     const string& desc：提示词
void printVector(const vector<string>& vec, const string& desc)
{
	cout << desc << "：";
	//auto自动推导变量类型 简化冗长的类型声明（如 vector<string>::const_iterator）
	for (const auto& s : vec)
	{
		cout << s << " ";
	}
	cout << endl;
}

