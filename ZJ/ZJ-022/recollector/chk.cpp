#include<bits/stdc++.h>
using namespace std;
int main()
{
	system("g++ recollector.cpp -o recollector -O2 -std=c++14");
	system("cp recollector3.in recollector.in");
	system("cp recollector3.ans recollector.ans");
	system("time ./recollector");
	system("diff -Zq recollector.out recollector.ans");
	return 0;
}