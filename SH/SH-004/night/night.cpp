#include<iostream>
#include<cstdio>
#include<algorithm>
#include<cassert>
#define rep(i, a, b) for(int i = (a); i <= (b); i++)
#define per(i, a, b) for(int i = (a); i >= (b); i--)
using namespace std;
const int N = 260;
int cs, n, m, a[N<<1], b[N<<1];

namespace SOLVE12{
int ans[N], c[N*3], cnt;
bool dfs(int l, int r){
	if(r-l+1 == m){
		rep(i, l, r) if(c[i] != b[i-l+1]) return 0;
		puts("Yes");
		rep(i, 1, n-m) printf("%d ", ans[i]);
		putchar('\n'); return 1;
	}
	int t = c[r+1]; c[r+1] = c[l] ^ c[l+1]; ans[++cnt] = 1;
	if(dfs(l+2, r+1)) return 1;
	c[r+1] = t; ans[cnt] = 2;
	t = c[l-1]; c[l-1] = c[r] ^ c[r-1];
	if(dfs(l-1, r-2)) return 1;
	cnt--; c[l-1] = t; return 0;
}

void BF(){
	cnt = 0;
	rep(i, n+1, n+n) c[i] = a[i-n];
	if(!dfs(n+1, n+n)) puts("No");
}
}

bool f[N<<1][N][3];

int ln;

void solve(){
	scanf("%d%d", &n, &m);
	int sum = 0;
	rep(i, 1, n) scanf("%d", &a[i]), sum ^= a[i];
	rep(i, 1, m) scanf("%d", &b[i]), sum ^= b[i];
	if(sum) {puts("No"); return;}
	if(m == 1){
		puts("Yes");
		rep(i, 1, n-m) printf("%d ", 1);
		putchar('\n'); return;
	}
	if(cs <= 2) return SOLVE12::BF();
	rep(i, 1, n) a[i+n] = a[i];
	rep(i, 1, n) rep(o, 1, 2){
		rep(j, i-1, i+n-1) rep(k, 0, m) rep(p, 0, 2) f[j][k][p] = 0;
		f[i-1][0][0] = 1;
		rep(j, i-1, i+n-2) rep(k, 0, m-1) rep(p, 0, 2) if(f[j][k][p]){
			int sum = 0;
			rep(l, j+1, i+n-1) if((sum ^= a[l]) == b[k+1]){
				int tp = p;
				if(p == 2 && l == j+1) continue;
				if(j < n && l >= n) tp = 0;
				else if(l == j+1) tp = 1;
				else if(tp) tp = 2;
				if(l <= n){
					if((l-j)%3 == o) f[l][k+1][tp] = 1;
				}
				else if(j >= n) {if((l-j)%3 == 3-o) f[l][k+1][tp] = 1;}
				else if(((l-n-n+j)%3+3)%3 == 3-o) f[l][k+1][tp] = 1;
			}
		}
		if(f[i+n-1][m][0] || f[i+n-1][m][1] || f[i+n-1][m][2]){
			// fprintf(stderr, "%d\n", f[6][3]);
			// ln += 2;
			// if(ln == 747){
			// 	fprintf(stderr, "%d %d\n", n, m);
			// 	rep(l, 1, n) fprintf(stderr, "%d ", a[l]);
			// 	fprintf(stderr, "\n");
			// 	rep(l, 1, m) fprintf(stderr, "%d ", b[l]);	
			// 	fprintf(stderr, "\n");
			// }
			puts("Yes");
			rep(l, 1, n-m) printf("%d ", 1);
			putchar('\n'); return;
		}
	}
	// ln++;
	puts("No"); return;
}

int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int T; scanf("%d%d", &cs, &T); while(T--) solve();
	return 0;
}
// g++ -std=c++14 -O2 -Wall -Wextra -Wno-unused-result -fsanitize=undefined night.cpp -o night && ./night