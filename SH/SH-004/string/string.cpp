#include<iostream>
#include<cstdio>
#include<algorithm>
#include<bitset>
#define rep(i, a, b) for(int i = (a); i <= (b); i++)
#define per(i, a, b) for(int i = (a); i >= (b); i--)
using namespace std;
const int N = 210, M = 3010;
// bool XXX;

char s[N];
int n, ch[N][2], fail[N], dep[N], chg[N][2];
void build(){
	rep(i, 0, n) ch[i][0] = 0, ch[i][1] = 0, fail[i] = 0, dep[i] = 0, chg[i][0] = 0, chg[i][1] = 0;
	rep(i, 0, n-1) ch[i][s[i+1]^48] = i+1;
	rep(i, 1, n) rep(j, 0, 1)
		if(!ch[i][j]) ch[i][j] = ch[fail[i]][j];
		else fail[ch[i][j]] = ch[fail[i]][j];
	rep(i, 1, n) dep[i] = dep[fail[i]] + (i != n);
	rep(i, 0, n) rep(j, 0, 1){
		chg[i][j] = chg[fail[i]][j];
		if(i != n && j < (s[i+1]^48)) chg[i][j]++;
	}
}

int k, lim;
bitset<M> f[M<<1][N][2];

void solve(){
	scanf("%d%d%s", &n, &k, s+1);
	lim = k<<1;
	if(n == 1 && s[1] == '0') {puts("Impossible"); return;}
	build();
	rep(i, 0, n) f[0][i][0].reset(), f[0][i][1].reset();
	rep(i, 0, n) f[0][i][1].set(k);
	int ans = 1;
	rep(i, 1, lim){
		rep(u, 0, n) rep(o, u==n, 1) f[i][u][o].reset();
		rep(u, 0, n) rep(o, u==n, 1) rep(p, 0, 1){
			int t = dep[ch[u][p]] + i * chg[u][p];
			if(ch[u][p] != n || o)
				f[i][u][o] |= f[i-1][ch[u][p]][o] >> t;
			else
				f[i][u][o] |= f[i-1][ch[u][p]][1] >> t;
		}
		if(f[i][0][0][0]) break;
		ans++;
	}
	if(ans > lim) {puts("Impossible"); return;}
	// fprintf(stderr, "%d\n", ans);
	int u = 0, o = 0, j = 0;
	per(i, ans, 1) rep(p, 0, 1){
		int t = dep[ch[u][p]] + i * chg[u][p];
		if(ch[u][p] != n || o){
			if(j+t <= k && f[i-1][ch[u][p]][o][j+t]){
				u = ch[u][p], j += t;
				putchar(p^48); break;
			}
		}
		else{
			if(j+t <= k && f[i-1][ch[u][p]][1][j+t]){
				u = ch[u][p], o = 1, j += t;
				putchar(p^48); break;
			}
		}
	}
	putchar('\n');
}

// bool YYY;
int main(){
	// cerr << (&YYY - &XXX)/1024./1024. << '\n';
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int c, T; scanf("%d%d", &c, &T); while(T--) solve();
	return 0;
}
// g++ -std=c++14 -O2 -Wall -Wextra -Wno-unused-result -fsanitize=undefined string.cpp -o string && ./string