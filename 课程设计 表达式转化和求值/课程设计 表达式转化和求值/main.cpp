//包含头文件
#include"Expression.h"
#include<iostream>
using namespace std;
int main()
{
	//第一组测试用例
	// 测试用例1：基础正常场景（无括号，加减乘除）
	cout << "\n===== 测试用例1：基础正常场景（3+4*5） =====" << endl;
	vector<string> infix1 = { "3", "+", "4", "*", "5" };
	vector<string> postfix1 = InfixtoPostfix(infix1);
	// 预期：3 4 5 * +
	printVector(postfix1, "中缀转后缀结果");  	
	int res1 = Evalpostfix(postfix1);
	// 预期：23
	cout << "求值结果：" << res1 << endl;  
	// 测试用例2：带括号的场景（(3+4)*5）
	cout << "\n===== 测试用例2：带括号的场景 ((3+4)*5)=====" << endl;
	vector<string> infix2 = { "(", "3", "+", "4", ")", "*", "5" };
	vector<string> postfix2 = InfixtoPostfix(infix2);
	// 预期：3 4 + 5 *
	printVector(postfix2, "中缀转后缀结果");  	
	int res2 = Evalpostfix(postfix2);
	// 预期：35
	cout << "求值结果：" << res2 << endl;  
	// 测试用例3：全运算符类型覆盖（减/除）（100 20 / 5 -）
	cout << "\n===== 测试用例3：减法+除法运算 (100 20 / 5 -)=====" << endl;
	vector<string> postfix3 = { "100", "20", "/", "5", "-" };
	vector<string> infix3 = PostfixtoInfix(postfix3);          
	// 预期：((100/20)-5)
	printVector(infix3, "后缀转中缀结果");
	int res3 = Evalpostfix(postfix3);
	cout << "求值结果：" << res3 << endl;
	// 测试用例4：混合优先级运算（2 3 4 * +）
	cout << "\n===== 测试用例4：混合优先级运算 (2 3 4 * +)=====" << endl;
	vector<string> postfix4 = { "2", "3", "4", "*", "+" };
	vector<string> infix4 = PostfixtoInfix(postfix4);         
	// 预期：(2+(3*4))
	printVector(infix4, "后缀转中缀结果");
	int res4 = Evalpostfix(postfix4);
	cout << "求值结果：" << res4 << endl;
	// 测试用例5：嵌套运算（9 2 + 4 *）
	cout << "\n===== 测试用例5：嵌套运算（括号优先）(9 2 + 4 *) =====" << endl;
	vector<string> postfix5 = { "9", "2", "+", "4", "*" };
	vector<string> infix5 = PostfixtoInfix(postfix5);       
	// 预期：((9+2)*4)
	printVector(infix5, "后缀转中缀结果");
	int res5 = Evalpostfix(postfix5);
	cout << "求值结果：" << res5 << endl;
	// 测试用例6：异常-操作数不足
	cout << "\n===== 测试用例6：异常-操作数不足 (3 + *) =====" << endl;
	vector<string> postfix6 = { "3", "+", "*" };
	vector<string> infix6 = PostfixtoInfix(postfix6);
	printVector(infix6, "后缀转中缀结果");
	// 预期：打印"表达式不合法：操作数不足"，返回-1
	int res6 = Evalpostfix(postfix6);  
	cout << "求值结果：" << res6 << endl;
	// 测试用例7：异常-非法字符
	cout << "\n===== 测试用例7：异常-非法字符 (3 4 ^ 5)=====" << endl;
	vector<string> postfix7 = { "3", "4", "^", "5" };
	// 预期：打印"包含非法字符：^"，返回空
	vector<string> infix7 = PostfixtoInfix(postfix7);  
	printVector(infix7, "后缀转中缀结果");
	int res7 = Evalpostfix(postfix7);
	cout << "求值结果：" << res7 << endl;


	////第二组测试用例
	//// 测试用例1：多层嵌套括号（((8-2)*(5+3))/4）
	//cout << "\n===== 测试用例1：多层嵌套括号 ((8-2)*(5+3))/4 =====" << endl;
	//vector<string> infix1 = { "(", "(", "8", "-", "2", ")", "*", "(", "5", "+", "3", ")", ")", "/", "4" };
	//vector<string> postfix1 = InfixtoPostfix(infix1);
	//// 预期：8 2 - 5 3 + * 4 /
	//printVector(postfix1, "中缀转后缀结果");
	//int res1 = Evalpostfix(postfix1);
	//// 预期：12
	//cout << "求值结果：" << res1 << endl;

	//// 测试用例2：多位数混合运算（123+45*6-78/9）
	//cout << "\n===== 测试用例2：多位数混合运算 (123+45*6-78/9)=====" << endl;
	//vector<string> infix2 = { "123", "+", "45", "*", "6", "-", "78", "/", "9" };
	//vector<string> postfix2 = InfixtoPostfix(infix2);
	//// 预期：123 45 6 * + 78 9 / -
	//printVector(postfix2, "中缀转中缀结果");
	//int res2 = Evalpostfix(postfix2);
	//// 预期：123+270-8=385（78/9整数除法结果为8）
	//cout << "求值结果：" << res2 << endl;

	//// 测试用例3：字母+数字混合操作数（a5 * b8 - c3）
	//cout << "\n===== 测试用例3：字母数字混合操作数 (a5 * b8 - c3)=====" << endl;
	//vector<string> postfix3 = { "a5", "b8", "*", "c3", "-" };
	//vector<string> infix3 = PostfixtoInfix(postfix3);
	//// 预期：((a5*b8)-c3)
	//printVector(infix3, "后缀转中缀结果");
	//// 注：字母操作数无法求值，Evalpostfix会因stoi失败报错，此处仅验证转中缀逻辑
	//cout << "注：字母操作数不支持求值，跳过求值步骤" << endl;

	//// 测试用例4：连续运算符优先级（9-3*2+18/6）
	//cout << "\n===== 测试用例4：连续运算符优先级 (9-3*2+18/6)=====" << endl;
	//vector<string> infix4 = { "9", "-", "3", "*", "2", "+", "18", "/", "6" };
	//vector<string> postfix4 = InfixtoPostfix(infix4);
	//// 预期：9 3 2 * - 18 6 / +
	//printVector(postfix4, "中缀转后缀结果");
	//int res4 = Evalpostfix(postfix4);
	//// 预期：9-6+3=6
	//cout << "求值结果：" << res4 << endl;

	//// 测试用例5：异常-除数为0（100 / 0）
	//cout << "\n===== 测试用例5：异常-除数为0 (100 / 0) =====" << endl;
	//vector<string> postfix5 = { "100", "0", "/" };
	//vector<string> infix5 = PostfixtoInfix(postfix5);
	//// 预期：(100/0)
	//printVector(infix5, "后缀转中缀结果");
	//// 预期：打印"除数不能为0"，返回-1
	//int res5 = Evalpostfix(postfix5);
	//cout << "求值结果：" << res5 << endl;

	//// 测试用例6：异常-括号不匹配（(10+20)*30）（缺少左括号）
	//cout << "\n===== 测试用例6：异常-括号不匹配 (10+20)*30) =====" << endl;
	//vector<string> infix6 = { "10", "+", "20", ")", "*", "30" };
	//vector<string> postfix6 = InfixtoPostfix(infix6);
	//// 预期：10 20 + ) 30 *（逻辑不合法，包含多余右括号）
	//printVector(postfix6, "中缀转后缀结果");
	//int res6 = Evalpostfix(postfix6);
	//// 预期：表达式不合法，返回0
	//cout << "求值结果：" << res6 << endl;

	//// 测试用例7：异常-运算符开头（+ 8 9 *）
	//cout << "\n===== 测试用例7：异常-运算符开头 (+ 8 9 *)=====" << endl;
	//vector<string> postfix7 = { "+", "8", "9", "*" };
	//// 预期：打印"该中缀表达式不合法"，返回空
	//vector<string> infix7 = PostfixtoInfix(postfix7);
	//printVector(infix7, "后缀转中缀结果");
	//int res7 = Evalpostfix(postfix7);
	//// 预期：打印"表达式不合法：操作数不足"，返回0
	//cout << "求值结果：" << res7 << endl;
	
	////第三组测试用例
	//// 测试用例1：全运算符嵌套组合（((7*8)-(9/3))+(10-5)）
	//cout << "\n===== 测试用例1：全运算符嵌套组合 ((7*8)-(9/3))+(10-5) =====" << endl;
	//vector<string> infix1 = { "(", "(", "7", "*", "8", ")", "-", "(", "9", "/", "3", ")", ")", "+", "(", "10", "-", "5", ")" };
	//vector<string> postfix1 = InfixtoPostfix(infix1);
	//// 预期：7 8 * 9 3 / - 10 5 - +
	//printVector(postfix1, "中缀转后缀结果");
	//int res1 = Evalpostfix(postfix1);
	//// 预期：(56-3)+5=58
	//cout << "求值结果：" << res1 << endl;

	//// 测试用例2：极限多位数嵌套（(9999-8888)*(7777-6666)）
	//cout << "\n===== 测试用例2：极限多位数嵌套 (9999-8888)*(7777-6666)=====" << endl;
	//vector<string> infix2 = { "(", "9999", "-", "8888", ")", "*", "(", "7777", "-", "6666", ")" };
	//vector<string> postfix2 = InfixtoPostfix(infix2);
	//// 预期：9999 8888 - 7777 6666 - *
	//printVector(postfix2, "中缀转后缀结果");
	//int res2 = Evalpostfix(postfix2);
	//// 预期：1111*1111=1234321（需确保编译器支持大整数，无溢出）
	//cout << "求值结果：" << res2 << endl;

	//// 测试用例3：纯字母操作数（(x+y)/(z-w)）
	//cout << "\n===== 测试用例3：纯字母操作数 (x+y)/(z-w)=====" << endl;
	//vector<string> postfix3 = { "x", "y", "+", "z", "w", "-", "/" };
	//vector<string> infix3 = PostfixtoInfix(postfix3);
	//// 预期：((x+y)/(z-w))
	//printVector(infix3, "后缀转中缀结果");
	//// 注：纯字母无法求值，跳过求值步骤
	//cout << "纯字母操作数不支持求值，跳过求值步骤" << endl;

	//// 测试用例4：优先级临界场景（6/2*3+4-1）
	//cout << "\n===== 测试用例4：优先级临界场景 (6/2*3+4-1)=====" << endl;
	//vector<string> infix4 = { "6", "/", "2", "*", "3", "+", "4", "-", "1" };
	//vector<string> postfix4 = InfixtoPostfix(infix4);
	//// 预期：6 2 / 3 * 4 + 1 -
	//printVector(postfix4, "中缀转后缀结果");
	//int res4 = Evalpostfix(postfix4);
	//// 预期：(3*3)+4-1=12
	//cout << "求值结果：" << res4 << endl;

	//// 测试用例5：异常-运算符冗余（5 + + 6）
	//cout << "\n===== 测试用例5：异常-运算符冗余 (5 + + 6) =====" << endl;
	//vector<string> infix5 = { "5", "+", "+", "6" };
	//vector<string> postfix5 = InfixtoPostfix(infix5);
	//// 预期：5 + 6 +（逻辑不合法，包含冗余+）
	//printVector(postfix5, "中缀转后缀结果");
	//int res5 = Evalpostfix(postfix5);
	//// 预期：打印"表达式不合法：操作数不足"，返回0
	//cout << "求值结果：" << res5 << endl;

	//// 测试用例6：异常-操作数冗余（8 9 10 +）
	//cout << "\n===== 测试用例6：异常-操作数冗余 (8 9 10 +) =====" << endl;
	//vector<string> postfix6 = { "8", "9", "10", "+" };
	//vector<string> infix6 = PostfixtoInfix(postfix6);
	//// 预期：栈剩余多余操作数，打印"该中缀表达式不合法"
	//printVector(infix6, "后缀转中缀结果");
	//int res6 = Evalpostfix(postfix6);
	//// 预期：打印"表达式不合法"，返回0
	//cout << "求值结果：" << res6 << endl;

	//// 测试用例7：异常-空操作数（"" 5 +）
	//cout << "\n===== 测试用例7：异常-空操作数 (\"\" 5 +)=====" << endl;
	//vector<string> postfix7 = { "", "5", "+" };
	//// 预期：空字符串非字母/数字，打印"包含非法字符："，返回空
	//vector<string> infix7 = PostfixtoInfix(postfix7);
	//printVector(infix7, "后缀转中缀结果");
	//int res7 = Evalpostfix(postfix7);
	//// 预期：空字符串无法转数字，求值逻辑异常（依编译器可能返回0或崩溃）
	//cout << "求值结果：" << res7 << endl;


	return 0;
}