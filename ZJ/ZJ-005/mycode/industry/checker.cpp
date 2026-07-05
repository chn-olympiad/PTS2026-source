#include <bits/stdc++.h>
using namespace std;
int main() {
	cerr << "cur judge 9 10 11 12:" << endl;
	// system("g++ industry.cpp -o industry -std=gnu++14 -O2 -fsanitize=undefined,address");
	system("g++ industry.cpp -o industry -std=gnu++14 -O2");
	system("ulimit -v 1024000");
	for (int i : {9, 10, 11, 12}) {
		char c[114];
		// sprintf(c, "./industry < industry%d.in > industry.out", i);
		sprintf(c, "cp industry%d.in industry.in", i);
		system(c);
		system("./industry");
		sprintf(c, "diff industry.out industry%d.ans -Z", i);
		if (system(c)) {
			cerr << "WA on:" << i << endl;
		}
	}
	return 0;
}