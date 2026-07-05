#include <bits/stdc++.h>
using namespace std;
#define getc getchar
inline long long read(){
	char c = getc() , f = 1;
	while (c > '9' || c < '0'){
		if (c == '-')f = -1;
		c = getc();
	}
	long long p = 0;
	while (c >= '0' && c <= '9'){
		p = p * 10 + c - '0';
		c = getc();
	}
	return p * f;
}
int _id , n , m , a[255] , b[255];
inline bool check(int s){
	deque <int> q;
	for (int i = 1;i <= n;++i)q.push_back(a[i]);
	for (int i = 0;i < (n - m);++i){
		int val = 0;
		if (s & (1 << i)){
			val ^= q.back();
			q.pop_back();
			val ^= q.back();
			q.pop_back();
			q.push_front(val);
		}else{
			val ^= q.front();
			q.pop_front();
			val ^= q.front();
			q.pop_front();
			q.push_back(val);
		}
	}
	for (int i = 1;i <= m;++i){
		if (b[i] != q.front())return 0;
		q.pop_front();
	}
	return 1;
}
namespace bf{
	inline void mian(){
		bool ff = 0;
		vector <int> ans;
		for (int s = 0;s < (1 << (n - m));++s){
			if (check(s)){
				ff = 1;
				for (int i = 0;i < (n - m);++i){
					if (s & (1 << i)){
						ans.push_back(2);
					}else{
						ans.push_back(1);
					}
				}
				break;
			}
		}
		if (!ff)puts("No");
		else{
			puts("Yes");
			for (auto x : ans)printf ("%d " , x);
			puts("");
		}
	}
}
namespace mm2{
	bool f[255][255][2];
	int sum[255] , g[255][2];
	inline void mian(){
		memset (f , 0 , sizeof f);
		memset (g , 0 , sizeof g);
		for (int i = 1;i <= n;++i)sum[i] = sum[i - 1] ^ a[i];
		f[1][n - 1][1] = f[2][n][0] = 1;
		g[2][1] = g[2][0] = -1;
		g[1][1] = g[1][0] = 1;
		for (int i = 1;i <= n;++i){
			g[i + 3][0] = g[i][0];
			g[i + 3][1] = g[i][1];
		}
		for (int len = n - 1;len >= 2;--len){
			for (int l = 1;l + len - 1 <= n;++l){
				int r = l + len - 1;
				int y = sum[r] ^ sum[l - 1] , x = sum[n] ^ y;
				if (f[l][r][0]){
					f[l + 1][r][1] = 1;
					f[l][r - 2][1] = 1;
					if (g[len][0]){
						//printf ("	0 %d %d %d %d\n" , l - 1 , len , n - r , g[len][0]);
						if (g[len][0] == -1)swap(x , y);
						if (x == b[1] && y == b[2]){
							puts("Yes");
							for (int i = 1;i <= n - m;++i)printf ("1 ");
							puts("");
							return;
						}
					}
				}
				if (f[l][r][1]){
					f[l][r - 1][0] = 1;
					f[l + 2][r][0] = 1;
					if (g[len][1]){
						//printf ("	1 %d %d %d %d\n" , l - 1 , len , n - r , g[len][1]);
						swap(x , y);
						if (g[len][1] == -1)swap(x , y);
						if (x == b[1] && y == b[2]){
							puts("Yes");
							for (int i = 1;i <= n - m;++i)printf ("1 ");
							puts("");
							return;
						}
					}
				}
			}
		}
		puts("No");
		return;
	}
}
signed main(){
	freopen ("night.in" , "r" , stdin);
	freopen ("night.out" , "w" , stdout);
	_id = read();
	int ___ = read();
	while (___--){
		n = read() , m = read();
		int xsum = 0;
		for (int i = 1;i <= n;++i){
			a[i] = read();
			xsum ^= a[i];
		}
		for (int i = 1;i <= m;++i){
			b[i] = read();
			xsum ^= b[i];
		}
		if (xsum){
			puts("No");
			continue;
		}
		if (n - m <= 18){
			bf::mian();
			continue;
		}
		if (m == 1){
			puts("Yes");
			for (int i = 1;i <= n - m;++i)printf ("1 ");
			puts("");
			continue;
		}
		if (m == 2){
			mm2::mian();
			continue;
		}
		puts("No");
	}
	return 0;
}
/*
g++ night.cpp -o a -Wall -std=gnu++14 -O2

Win@2026SX_Day1#AK!
*/
