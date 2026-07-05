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

int SUB, n, m, a[302], b[302], s[302], c[1003];

int sub_1() {
	int N = (1 << (n - m)) - 1;
	for(int s = 0; s <= N; s++) {
		int l = n + 1, r = n + n;
		for(int i = 1; i <= n; i++) c[n + i] = a[i];
		for(int i = 0; i < n - m; i++) 
			if(s & (1 << i)) c[--l] = (c[r] ^ c[r - 1]), r -= 2;
			else c[++r] = (c[l] ^ c[l + 1]), l += 2;
		int flg = 1;
		for(int i = l; i <= r; i++) flg &= (c[i] == b[i - l + 1]);
		if(flg) {
			puts("Yes");
			for(int i = 0; i < n - m; i++) 
				cout << ((s >> i) & 1) + 1 << " \n"[i == n - m - 1];
			return 0;
		}
	}
	return 1;
}
int sub_2() {
	int sum = 0;
	for(int i = 1; i <= n; i++) sum ^= a[i];
	if(sum != b[1]) return 1;
	puts("Yes");
	for(int i = 1; i < n; i++) cout << 1 << " \n"[i == n - 1];
	return 0;
}
void sub_3() {
	for(int i = 1; i <= n; i++) s[i] = s[i - 1] ^ a[i];
	for(int i = 1; i <= n; i++) for(int j = 0; j < i; j++) {
		if((s[i] ^ s[j]) == b[1]) {

		}
		if((s[i] ^ s[j]) == b[2]) {

		}
	}
}
int sub_b() {
	if(m < 3) return -1;
	for(int i = 1; i <= 3; i++) if(a[i] != 1 || b[i] != 1) return -1;
	for(int i = 4; i <= n; i++) if(a[i] & 1) return -1;
	for(int i = 4; i <= m; i++) if(b[i] & 1) return -1;
	int sum = 0, p = 4, len = 0;
	for(int i = 4; i <= n; i++) {
		if(p > m) return 1;
		sum ^= a[i], len++;
		if(sum == b[p] && len % 4 == 0) 
			p++, len = sum = 0;
	}
	if(p < m) return 1;
	puts("Yes\n");
	return 0;
}
int solve() {
	n = rd(), m = rd();
	for(int i = 1; i <= n; i++) a[i] = rd();
	for(int i = 1; i <= m; i++) b[i] = rd();
	if(n == m) {
		for(int i = 1; i <= n; i++) if(a[i] != b[i]) return 1;
		puts("Yes\n");
		return 0;
	}
	if(n <= 15) return sub_1();
	if(m == 1) return sub_2();
	{ int t = sub_b(); if(t != -1) return t; }
	return 0;
}
signed main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	SUB = rd(); for(int _ = rd(); _--; ) if(solve()) puts("No");
	return 0;
}
/*

0 1
3 2
3 4 2
6 3


g++ night.cpp -o t -std=gnu++14 -O2 -static -Wall
*/