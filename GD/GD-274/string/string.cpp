#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<vector>
#include<queue>
using namespace std;
#define int long long
inline int read() {
	int a = 0, b = 1; char c = getchar();
	while(c < '0' || c > '9') b = ((c == '-') ? (-b) : b), c = getchar();
	while(c >= '0' && c <= '9') a = (a << 3) + (a << 1) + (c - '0'), c = getchar();
	return a * b;
}
int C, T;
int n, k;
char c[1000010];
string str[300]; int scnt = 0;
void solve1() {
	string cc = "";
	for(int i = 1; i <= n; i++) cc += c[i];
	for(int len = 1; len <= 15; len++) {
		for(int S = 0; S < (1 << len); S++) {
			string s = "";
			for(int i = 0; i < len; i++) s += char(((S >> i) & 1) + '0');
			scnt = 0;
			int flg = 0;
			for(int i = 0; i < len; i++) {
				for(int j = 1; j <= len - i; j++) {
					str[++scnt] = s.substr(i, j);
					if(str[scnt] == cc) flg = 1;
				}
			}
			sort(str + 1, str + scnt + 1);
			if(flg) {
				int kk = 0;
				while(kk < scnt && str[kk + 1] < cc) kk++;
				if(kk == k) {
					cout << s << '\n';
					return;
				}
			}
		}
	}
	puts("Impossible");
}
void solve2() {
	if(n * (n + 1) / 2 - 1 > k) {puts("Impossible"); return;}
	for(int i = 1; i <= n; i++) putchar('0');
	k -= n * (n + 1) / 2 - 1;
	for(int j = n - 1; k > 0; j = min(j + 1, n - 1)) {
		if(k == 0) break;
		if(k >= j) putchar('0'), k -= j;
		else putchar('1'), j = 0;
	}
	putchar('\n');
}
signed main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	C = read(), T = read();
	while(T--) {
		n = read(), k = read();
		scanf("%s", c + 1);
		if(C >= 1 && C <= 3) solve1();
		if(C >= 4 && C <= 6) solve2();
	}
	return 0;
}
