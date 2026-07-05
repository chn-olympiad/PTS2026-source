#include <bits/stdc++.h>
using namespace std;
int main() {
	cerr << "cur judge fake:" << endl;
	system("g++ grader_fake.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -fsanitize=undefined,address");
	for (int i = 1; i <= 8; i++) {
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