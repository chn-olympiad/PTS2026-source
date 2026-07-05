#include <bits/stdc++.h>
using namespace std;
int main() {
	cerr << "cur judge UB:" << endl;
	system("g++ string.cpp -o string -fsanitize=undefined,address -std=c++14 -O2");
	char c[114];
	for (int i = 1; i <= 5; i++) {
		sprintf(c, "cp string%d.in string.in", i);
		system(c);
		sprintf(c, "cp string%d.ans string.ans", i);
		system(c);
		system("./string");
		system("./checker");
	}
	return 0;
}