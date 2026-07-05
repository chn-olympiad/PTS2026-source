#include <bits/stdc++.h>
using namespace std;

const int MXN = 202;
const int MXK = 3001;
const int MXB = 100;
const short INF = 30000;

int c, t, n, k;
short ns, J, U;
char s[MXN], res[MXN * 1000];
int nxt[MXN], tr[MXN][2], b[MXN], cnt[MXN], tp;
short f[2][MXK][MXB][MXN], px[2][MXK][MXB][MXN], pi[2][MXK][MXB][MXN], pj[2][MXK][MXB][MXN], pu[2][MXK][MXB][MXN], pv[2][MXK][MXB][MXN];

int read(){
	int x = 0;
	char c = getchar();
	for(;c < '0' || c > '9';) c = getchar();
	for(;c >= '0' && c <= '9';c = getchar()) x = (x << 1) + (x << 3) + (c ^ 48);
	return x;
}

int main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int i, j, x, u, v;
	c = read();
	for(t = read();t;--t){
		n = read();
		k = read();
		scanf("%s", s + 1);
		for(i = 1, j = 0;i < n;)
			if(s[i + 1] == s[j + 1]) nxt[++i] = ++j;
			else if(j) j = nxt[j];
			else nxt[++i] = 0;
		for(i = 0;i <= n;++i)
			for(j = 0;j < 2;++j)
				if(j == s[i + 1] - '0') tr[i][j] = i + 1;
				else if(i) tr[i][j] = tr[nxt[i]][j];
				else tr[i][j] = 0;
		for(i = 0;i <= n;++i){
			b[i] = cnt[i] = 0;
			j = i;
			if(j == n) j = nxt[j];
			for(;j;j = nxt[j]) ++b[i];
			j = i;
			if(j == n) j = nxt[j];
			for(;;j = nxt[j]){
				if(s[j + 1] == '1') ++cnt[i];
				if(j == 0) break;
			}
		}
		for(x = 0;x < 2;++x)
			for(i = 0;i <= k;++i)
				for(j = 0;j <= min(k, MXB - 1);++j)
					for(u = 0;u <= n;++u) f[x][i][j][u] = INF;
		f[0][0][0][0] = 0;
		for(x = 0;x < 2;++x)
			for(i = 0;i <= k;++i)
				for(j = 0;j <= min(k, MXB - 1);++j){
					for(u = 0;u <= n;++u){
						if(f[x][i][j][u] == INF) continue;
						for(v = 0;v < 2;++v){
							short nu = tr[u][v], nj = j + (v == 0 ? cnt[u] : 0), ni = i + nj + b[nu], nx = x | (nu == n);
							if(ni > k) continue;
							if(f[x][i][j][u] + 1 < f[nx][ni][nj][nu]){
								f[nx][ni][nj][nu] = f[x][i][j][u] + 1;
								px[nx][ni][nj][nu] = x;
								pi[nx][ni][nj][nu] = i;
								pj[nx][ni][nj][nu] = j;
								pu[nx][ni][nj][nu] = u;
								pv[nx][ni][nj][nu] = v;
							}
						}
					}
					u = 0;
					if(f[x][i][j][u] == INF) continue;
					for(v = 0;v < 2;++v){
						short nu = tr[u][v], nj = j + (v == 0 ? cnt[u] : 0), ni = i + nj + b[nu], nx = x | (nu == n);
						if(ni > k) continue;
						if(f[x][i][j][u] + 1 < f[nx][ni][nj][nu]){
							f[nx][ni][nj][nu] = f[x][i][j][u] + 1;
							px[nx][ni][nj][nu] = x;
							pi[nx][ni][nj][nu] = i;
							pj[nx][ni][nj][nu] = j;
							pu[nx][ni][nj][nu] = u;
							pv[nx][ni][nj][nu] = v;
						}
					}
				}
		ns = INF;
		for(j = 0;j <= min(k, MXB - 1);++j)
			for(u = 0;u <= n;++u)
				if(f[1][k][j][u] < ns){
					ns = f[1][k][j][u];
					J = j;
					U = u;
				}
		if(ns == INF) puts("Impossible");
		else{
			tp = 0;
			for(x = 1, i = k, j = J, u = U;x || i || j || u;){
				short nx = px[x][i][j][u], ni = pi[x][i][j][u], nj = pj[x][i][j][u], nu = pu[x][i][j][u];
				res[tp++] = pv[x][i][j][u] + '0';
//				printf("%d %d %d %d ->(%d) %d %d %d %d\n", nx, ni, nj, nu, pv[x][i][j][u], x, i, j, u);
				x = nx;
				i = ni;
				j = nj;
				u = nu;
			}
			for(i = tp - 1;i >= 0;--i) putchar(res[i]);
			putchar('\n');
		}
	}
	return 0;
}
