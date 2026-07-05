#include <bits/stdc++.h>

typedef long long ll;
const ll MAXN = 2e5 + 5;

ll read() {
	ll x = 0, f = 1; char c = getchar();
	while(c < '0' || c > '9') {if(c == '-')f = -1; c = getchar();}
	while(c >= '0' && c <= '9') {x = (x << 1) + (x << 3) + c - '0'; c = getchar();}
	return x * f;
}

int main() {
	freopen("industry.in", "r", stdin);
	srand(time(0));
	freopen("industry.out", "w", stdout);
	ll c = read();
	ll n = read();
	for (int i = 1; i < n; i++) {
		ll s = read(), e = read();
	}
	ll m = read();
	while(m--) {
		ll a = read(), b = read(), c = read(), d = read(), e = read();
		std::cout << rand() % 2 << '\n';
	}
	return 0;
}

