#include <bits/stdc++.h>
#define int long long
#define inf 1e18
#define mod 1000000007
using namespace std;
const int maxn = 1e5 + 100;
inline int read() {
	int x = 0 , f = 1;
	char ch = getchar();
	while(ch > '9' || ch < '0') {
		if(ch == '-') f = -1;
		ch = getchar();
	}
	while(ch >= '0' && ch <= '9') {
		x = x * 10 + ch - 48;
		ch = getchar();
	}
	return x * f;
}
inline void write(int x) {
	if(x < 0) putchar('-') , x = -x;
	if(x >= 10) write(x / 10);
	putchar(x % 10 + '0');
}
inline void writeh(int x) {
	write(x);
	putchar('\n');
}
inline void writek(int x) {
	write(x);
	putchar(' ');
}
int c , t , n , m , a[maxn] , b[maxn];
signed main() {
	freopen("night.in" , "r" , stdin);
	freopen("night.out" , "w" , stdout);
	c = read();
	t = read();
	if(c == 3) {
		while(t--) {
			n = read();
			m = read();
			int ans = 0;
			for(int i = 1; i <= n; ++i) a[i] = read() , ans ^= a[i];
			for(int i = 1; i <= m; ++i) b[i] = read();
			if(ans != b[1]) cout << "No" << '\n';
			else {
				cout << "Yes" << '\n';
				for(int i = 1; i <= n - m; ++i) cout << 1 << ' ';
				cout << '\n';
			}
		}
		return 0;
	}
	while(t--) {
		n = read();
		m = read();
		int maxx = ((1 << (n - m)) - 1);
		for(int i = 1; i <= n; ++i) a[i] = read();
		for(int i = 1; i <= m; ++i) b[i] = read();
		bool tmp = 0;
		for(int i = 0; i <= maxx; ++i) {
			deque<int> q;
			for(int j = 1; j <= n; ++j) q.push_back(a[j]);
			for(int j = 0; j < n - m; ++j) {
				if(i & (1 << j)) {
					int a = q.back() , b;
					q.pop_back();
					b = q.back();
					q.pop_back();
					q.push_front(a ^ b);
				}else {
					int a = q.front() , b;
					q.pop_front();
					b = q.front();
					q.pop_front();
					q.push_back(a ^ b);
				}
			}
			bool flag = 1;
			for(int j = 1; j <= m; ++j , q.pop_front()) {
				if(b[j] != q.front()) {
					flag = 0;
					break;
				}
			} 
			if(flag) {
				tmp = 1;
				cout << "Yes" << '\n';
				for(int j = 0; j < n - m; ++j) cout << ((i >> j) & 1) + 1 << ' ';
				cout << '\n';
				break;
			}
		}
		if(!tmp) cout << "No" << '\n';
	}
	return 0;
}