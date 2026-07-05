#include<bits/stdc++.h>
//#define int long long
#define ll long long
#define PII pair<int, int>
#define Kg putchar(' ')
#define Ed putchar('\n')
//bool __begin__;
using namespace std;
const ll N = 1010, inf = 1e9, INF = 1e18;
template<class T> inline void read(T &x){x = 0;int f = 1;char ch = getchar();for(; ch < '0' || ch > '9'; ch = getchar()){if(ch == '-'){f = -1;}}for(; ch >= '0' && ch <= '9'; ch = getchar()){x = (x << 3) + (x << 1) + (ch ^ 48);}x *= f;}
template<class T> inline void print(T x){if(x < 0){putchar('-'), print(-x);}else if(x < 10){putchar(x ^ 48);}else{print(x / 10), putchar(x % 10 + '0');}}
int n, m;
int c, T, a[N], b[N];
int q[N], hd, tl;
//bool __end__;
signed main(){
//	printf("%lldMB\n", (&__begin__ - &__end__) >> 20);
//	freopen("night2.in", "r", stdin);
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	read(c), read(T);
	while(T--){
		read(n), read(m);
		for(int i = 1; i <= n; i++) read(a[i]);
		for(int i = 1; i <= m; i++) read(b[i]);
		if(m == 1){
			for(int i = 2; i <= n; i++) a[1] ^= a[i];
			if(a[1] == b[1]){
				puts("Yes");
				for(int i = 1; i <= n - m; i++){
					print(1), Ed;
				}
			}
			else puts("No");
		}
		else if(n == m){
			puts("Yes"), Ed;
		}
		else{
			int fl = 1;
			for(int i = 0; i < 1 << (n - m); i++){
				hd = n + 1, tl = hd - 1;
				for(int j = 1; j <= n; j++) q[++tl] = a[j];
				for(int j = 1; j <= (n - m); j++){
					if((i >> (j - 1) & 1)){
						q[--hd] = q[tl] ^ q[tl - 1];
						tl -= 2;
					}
					else{
						q[++tl] = q[hd] ^ q[hd + 1];
						hd += 2;
					}
				}
				int ffl = 1;
				for(int j = 1; j <= m; j++){
//					print(q[hd + j - 1]), Kg;
					ffl &= (q[hd + j - 1] == b[j]);
				}
//				Ed;
				if(ffl){
					fl = 0;
					puts("Yes");
					for(int j = 1; j <= (n - m); j++){
						print((i >> (j - 1) & 1) + 1), Kg;
					}Ed;
					break;
				}
			}
			if(fl) puts("No");
		}
	}
	return 0;
}

