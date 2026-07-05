#include <bits/stdc++.h>
using namespace std;
int main() {
	system("g++ data.cpp -o data -std=c++14 -O2 -static");
	system("g++ test.cpp grader.cpp -o test -std=c++14 -O2 -static");
	for(int i = 1; i; i++) {
		cout << "Test " << i << ":\n";
		system("./data");
		system("./test");
	}
	return 0;
}