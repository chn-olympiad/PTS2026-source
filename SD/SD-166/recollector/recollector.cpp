# include <bits/stdc++.h>
# define int long long

using namespace std;

inline int read () {
	int x = 0, f = 1; char ch = getchar();
	while (!isdigit(ch)) {if (ch == '-') f = -1; ch = getchar();}
	while (isdigit(ch)) {x = x * 10 + ch - 48; ch = getchar();}
	return x * f;
}

int C, T;

signed main () {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	
	srand(time(NULL));
	
	C = read(); T = read();
	while (T --) {
		printf("%lld\n", rand() * rand() % 998244353);
	}
	
	return 0;
}




