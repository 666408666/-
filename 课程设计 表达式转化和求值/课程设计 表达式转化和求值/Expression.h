//函数声明
#pragma once
#include<iostream>
using namespace std;
#include<vector>
//比较运算符的优先级
//const string& op：传入运算符
int precedence(const string& op);
//将中缀表达式转化为后缀表达式
//vector<string>& infix：传入中缀表达式
vector<string> InfixtoPostfix(vector<string>& infix);
//后缀表达式转化为中缀表达式
//vector<string>& postfix：传入后缀表达式
vector<string> PostfixtoInfix(vector<string>& postfix);
//计算两个数的运算结果
//int num1, int num2：传入数字  char op：传入运算符
int Calculate(int num1, int num2, char op);
//后缀表达式求值
//vector<string> postfix：传入后缀表达式
int Evalpostfix(vector<string> postfix);
// 辅助函数：打印vector<string>
//const vector<string>& vec ：传入表达式     const string& desc：提示词
void printVector(const vector<string>& vec, const string& desc);

