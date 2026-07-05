#include <bits/stdc++.h>
using namespace std;
int main() {
	cerr << "cur judge UB:" << endl;
	system("g++ recollector.cpp -o recollector -fsanitize=undefined,address -std=c++14 -O2");
	char c[114];
	for (int i = 1; i <= 7; i++) {
		sprintf(c, "cp recollector%d.in recollector.in", i);
		system(c);
		system("./recollector");
		sprintf(c, "diff recollector.out recollector%d.ans", i);
		if (system(c)) {
			cerr << "WA" << endl;
		}
		// sprintf("cp recollector%d.in recollector.in", i);
	}
	cerr << "AC" << endl;
	cerr << "cur judge time:" << endl;
	system("g++ recollector.cpp -o recollector -std=c++14 -O2");
	system("ulimit -v 1024000");
	for (int i = 1; i <= 7; i++) {
		sprintf(c, "cp recollector%d.in recollector.in", i);
		system(c);
		system("./recollector");
		sprintf(c, "diff recollector.out recollector%d.ans", i);
		if (system(c)) {
			cerr << "WA" << endl;
		}
		// sprintf("cp recollector%d.in recollector.in", i);
	}
	cerr << "AC" << endl;
	return 0;
}