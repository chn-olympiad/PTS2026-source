#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 155, M = N * N / 2, K = 2005, S = 4000000;queue<int> q;
int tid, t, n, w, m, lim, ps[M], to[M][2], nx[M], ans, anz, _d;string a;
bitset<K> _f[S], __f;bool vis[S];
inline int New(){m ++, ps[m] = 0, to[m][0] = to[m][1] = -1;return m;}
inline bitset<K>& f(int i, int j, int z){vis[_d = (i * (m + 1) + j) * 2 + z] = 1;return _f[_d];}
int main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	cin >> tid >> t;
	while (t --){cin >> n >> w >> a, a = ' ' + a, m = -1, New();
		for (int i = 0;i < S;i ++) if (vis[i]) vis[i] = 0, _f[i].reset();
		for (int i = 1, u;i <= n;i ++){u = 0;
			for (int j = i;j >= 1;j --){
				int& v = to[u][a[j] - '0'];
				if (v == -1) v = New();u = v;
				while (j + ps[u] <= i && a[1 + ps[u]] == a[j + ps[u]]) ps[u] ++;
			}
		}lim = n + (w / n + 5) * 5;
		while ((lim * (m + 1) + m) * 2 + 1 >= S) lim --;
		for (int x : {0, 1})
		if (to[0][x] == -1) to[0][x] = 0;
		else nx[to[0][x]] = 0, q.push(to[0][x]);
		for (int u;q.size();){u = q.front(), q.pop();
			for (int x : {0, 1}){int& v = to[u][x];
				if (v == -1) v = to[nx[u]][x];
				else nx[v] = to[nx[u]][x], q.push(v);
			}
		}ans = -1, f(0, 0, 0)[0] = 1;
		for (int i = 1;i <= lim;i ++){
			for (int j = 0;j <= m;j ++)
			for (int z : {0, 1}) for (int x : {0, 1}){
				int v = to[j][x], d;
				if (ps[v] == n) d = n - 1;
				else if (a[ps[v] + 1] == '0') d = ps[v];
				else d = i;
				f(i, v, z | (v == m)) |= f(i - 1, j, z) << d;
			}
			for (int j = 0;j <= m;j ++) if (f(i, j, 1)[w]){ans = i, anz = j;break;}
			if (ans != -1) break;
		}
		if (ans == -1){cout << "Impossible\n";continue;}
		for (int i = ans, nj = anz, nz = 1, nk = w;i >= 1;i --){
			for (int j = 0;j <= m;j ++)
			for (int z : {0, 1}) for (int x : {0, 1}){
				int v = to[j][x], d;
				if (ps[v] == n) d = n - 1;
				else if (a[ps[v] + 1] == '0') d = ps[v];
				else d = i;
				if (v != nj || (z | (v == m)) != nz) continue;
				if (d <= nk && f(i - 1, j, z)[nk - d]){
					cout << x, nj = j, nz = z, nk -= d;
					goto Nxt;
				}
			}Nxt:;
		}cout << '\n';
	}
}
