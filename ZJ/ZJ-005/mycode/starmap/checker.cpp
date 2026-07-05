#include <bits/stdc++.h>
using namespace std;
int main() {
	cerr << "cur judge fake:" << endl;
	system("ulimit -v 1024000");
	system("g++ grader_fake.cpp starmap.cpp -o starmap -std=gnu++14 -O2");
	for (int i = 1; i <= 8; i++) {
		char c[114];
		sprintf(c, "./starmap < starmap%d.in > starmap.out", i);
		system(c);
		sprintf(c, "diff starmap.out starmap%d.ans -Z", i);
		if (system(c)) {
			cerr << "WA on:" << i << endl;
		}
	}
	cerr << "cur judge real:" << endl;
	system("g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2");
	for (int i : {1, 2, 3, 4, 5}) {
		char c[114];
		sprintf(c, "./starmap < starmap%d.in > starmap.out", i);
		system(c);
		sprintf(c, "diff starmap.out starmap%d.ans -Z", i);
		if (system(c)) {
			cerr << "WA on:" << i << endl;
		}
	}
	return 0;
}