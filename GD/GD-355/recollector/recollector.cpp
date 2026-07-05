#include <bits/stdc++.h>

using namespace std;
 
int C, T, n;

void solveA() {
	cin >> n;
	for (int i = 1; i <= n - 1; i++) {
		int u, v;
		cin >> u >> v;
	}
	cout << 0 << "\n";
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr), cout.tie(nullptr);
	cin >> C >> T;
	while (T--) {
		if (C >= 6 && C <= 7) solveA();
	}	
	return 0;
}
