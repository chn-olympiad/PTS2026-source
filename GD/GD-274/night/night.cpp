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
int C, T, n, m, a[260], b[260], s[260];
deque<int> q;
signed main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	C = read(), T = read();
	while(T--) {
		n = read(), m = read();
		for(int i = 1; i <= n; i++) a[i] = read();
		for(int i = 1; i <= m; i++) b[i] = read();
		for(int i = 1; i <= n; i++) s[i] = a[i - 1] ^ a[i];
		if(m == 1) {
			if(s[n] != b[1]) puts("No");
			else {
				puts("Yes"); for(int i = 1; i < n; i++) printf("1 "); puts("");
			}
		}
		else if(0) {
//			bool flg = 0;
//			for(int i = 0; i < n; i++) {
//				for(int j = i + 1; j <= n; j++) {
//					if((s[j] ^ s[i]) == b[1] && (s[n] ^ s[j] ^ s[i] == b[2])) {
//						puts("Yes"); 
//						flg = 1;
//					}
//					else if((s[j] ^ s[i]) == b[2] && (s[n] ^ s[j] ^ s[i] == b[1]) {
//						
//					}
//					if(flg) break;
//				}
//				if(flg) break;
//			}
		}
		else {
			int FLG = 1;
			for(int S = 0; S < (1 << (n - m)); S++) {
				for(int i = 1; i <= n; i++) q.push_back(a[i]);
				for(int i = 0; i < n - m; i++) {
					if((S >> i) & 1) {
						int a = q.back(); q.pop_back();
						int b = q.back(); q.pop_back();
						q.push_front(a ^ b);
					}
					else {
						int a = q.front(); q.pop_front();
						int b = q.front(); q.pop_front();
						q.push_back(a ^ b);
					}
				}
				int flg = 1;
				for(int i = 1; i <= m; i++) {
					if(q.front() != b[i]) flg = 0;
					q.pop_front();
				}
				if(flg) {
					puts("Yes"); FLG = 0;
					for(int i = 0; i < n - m; i++) printf("%lld ", ((S >> i) & 1) + 1); puts("");
					break;
				}
			}
			if(FLG) puts("No");
		}
	}
	return 0;
}
