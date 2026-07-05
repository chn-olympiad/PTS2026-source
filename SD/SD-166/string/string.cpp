# include <bits/stdc++.h>

using namespace std;

inline int read () {
	int x = 0, f = 1; char ch = getchar();
	while (!isdigit(ch)) {if (ch == '-') f = -1; ch = getchar();}
	while (isdigit(ch)) {x = x * 10 + ch - 48; ch = getchar();}
	return x * f;
}

const int N = 2e2 + 10;

int C, T, n, k;
char s[N];

signed main () {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	
	C = read(); T = read();
	
	while (T --) {
		n = read(); k = read();
		scanf("%s", s + 1);
		
		printf("00%s\n", s + 1);
	}
	
	return 0;
}




