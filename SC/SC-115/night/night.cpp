#include<bits/stdc++.h>
#define lowbit(x) x & (-x)
#define fi first
#define se second
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
const int N = 255;
inline ll read(){
	ll x = 0, f = 1;
	char c = getchar();
	while(c < '0' || c > '9'){
		if(c == '-')
		  f = -1;
		c = getchar();
	}
	while(c >= '0' && c <= '9'){
		x = (x << 1) + (x << 3) + (c ^ 48);
		c = getchar();
	}
	return x * f;
}
inline void write(ll x){
	if(x < 0){
		putchar('-');
		x = -x;
	}
	if(x > 9)
	  write(x / 10);
	putchar(x % 10 + '0');
}
mt19937 R(time(0));
int c, T, n, m;
int a[N], b[N];
inline void solve(){
	int s1 = 0, s2 = 0;
	n = read(), m = read();
	for(int i = 1; i <= n; ++i)
	  a[i] = read(), s1 ^= a[i];
	for(int i = 1; i <= m; ++i)
	  b[i] = read(), s2 ^= b[i];
	if(m == 1){
		if(s1 == b[1]){
			puts("Yes");
			for(int i = 1; i < n; ++i){
				write(2);
				putchar(' ');
			}
			putchar('\n');
		}
		else
		  puts("No");
		return ;
	}
	if(s1 != s2){
		puts("No");
		return ;
	}
	if(n <= 16){
		for(int S = 0; S < (1 << (n - m)); ++S){
			deque<int> Q;
			for(int i = 1; i <= n; ++i)
			  Q.push_back(a[i]);
			for(int i = 0; i < n - m; ++i){
				if((S >> i) & 1){
					int x = Q.front();
					Q.pop_front();
					int y = Q.front();
					Q.pop_front();
					Q.push_back(x ^ y);
				}
				else{
					int x = Q.back();
					Q.pop_back();
					int y = Q.back();
					Q.pop_back();
					Q.push_front(x ^ y);
				}
			}
			bool flag = 1;
			for(int i = 1; i <= m; ++i){
				if(b[i] != Q.front()){
					flag = 0;
					break;
				}
				Q.pop_front();
			}
			if(flag){
				puts("Yes");
				for(int i = 0; i < n - m; ++i){
					write(((S >> i) & 1) ? 1 : 2);
					putchar(' ');
				}
				putchar('\n');
				return ;
			}
		}
		puts("No");
		return ;
	}
	puts("Yes");
	for(int i = 0; i < n - m; ++i){
		write((R() & 1) ? 1 : 2);
		putchar(' ');
	}
	putchar('\n');
}
int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	c = read(), T = read();
	while(T--)
	  solve();
	return 0;
}