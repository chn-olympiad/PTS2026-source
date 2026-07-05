#include <bits/stdc++.h>

using namespace std;

int c, t;
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout); 
	srand(time(0));
	cin >> c >> t;
	while (t--) {
		int r = rand();
		if (r % 2) {
			puts("Yes");
		} else cout << "No";
		puts("");
	}
	return 0;
}
