#include <bits/stdc++.h>
#define ll long long
#define inf 2147483647 //9223372036854775807
using namespace std;

inline int rd() {
	int x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') { if(ch == '-') f = -1; ch = getchar(); }
	while(ch >= '0' && ch <= '9') x = x * 10 + ch - 48, ch = getchar();
	return x * f;
}

int SUB;

void solve() {
	int n = rd(), k = rd();
	string str; cin >> str;
	for(int len = n; len <= 15; len++) {
		int N = (1 << len) - 1;
		for(int s = 0; s <= N; s++) {
			string t;
			for(int i = 0; i < len; i++)
				if(s & (1 << i)) t += '1';
				else t += '0';
			int cnt = 0;
			for(int i = 1; i <= len; i++) {
				for(int j = 0; j + i - 1 < len; j++) {
					string p(t, j, i);
					cnt += (p < str);
				}
			} 
			if(cnt == k) {
				cout << t << '\n';
				return;
			}
		}
	}
	cout << "Impossible\n";
}
signed main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	SUB = rd(); for(int _ = rd(); _--; ) solve();
	return 0;
}
/*
g++ string.cpp -o t -std=gnu++14 -O2 -static -Wall
*/