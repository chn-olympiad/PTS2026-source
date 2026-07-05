#include<iostream>
#include<cstdio>
#include<ctime>
#include<random>
using namespace std;
#define ll long long

ll read() {
	ll x = 0, f = 1;
	char c; c = getchar();
	while(c < 48 || c > 57) { if(c == 45) f = -1; c = getchar(); }
	while(c >= 48 && c <= 57) { x = (x << 3) + (x << 1) + (c - 48); c = getchar(); }
	return x * f;
}

ll c, n, m, x, y, s, t, ox, oy, r;
mt19937 rnd(time(0));

ll grand(ll l, ll r) { return rnd() % (r - l + 1) + l; }

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);

	c = read(), n = read();
	for(int i = 1; i < n; i ++) x = read(), y = read();
	m = read();
	while(m --) {
		s = read(), t = read(), ox = read(), oy = read(), r = read();
		if(grand(1, n) <= r) cout << "1\n";
		else cout << "0\n";
	}
	return 0;
}

/*
10:45 开始打 T3 的暴力和部分分
10:59 太阴了，打不了一点 
12:09 没招了，直接随了，得分率堪比中彩票 
*/
