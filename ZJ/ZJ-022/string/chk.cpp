#include<bits/stdc++.h>
using namespace std;
int main()
{
	system("g++ string.cpp -o string -O2 -std=c++14");
	system("cp string1.in string.in");
	system("cp string1.ans string.ans");
	system("time ./string");
	system("diff -Zq string.out string.ans");
	return 0;
}