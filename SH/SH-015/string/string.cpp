#include <bits/stdc++.h>
#define FOR(i, l, r) for (int i = (l); i <= (r); ++i)
#define ROF(i, r, l) for (int i = (r); i >= (l); --i)
#define PII pair<int, int>
#define SZ(v) int((v).size())
#define allc(v) (v).begin(), (v).end()
#define popc(x) __builtin_popcount(x)
#define MP make_pair
#define PB push_back
#define FI first
#define SE second
using namespace std;
using ll = long long;
using ld = long double;
using ull = unsigned long long;
bool Mbe;
int cid;
namespace lyl {
	const int N = 2e2 + 5;
	const int M = 255;
	const int K = 3e3 + 5;
	const int inf = 0x3f3f3f3f;
	int n, k, nxt[N], tr[N][2], diff[N][2], ans, dep[N], vis[N][M][K][2];
	bool flag[N];
	string s;
	queue<int> q;
	string dfs(int u, int cnt, int s, bool t) {
		if (vis[u][cnt][s][t] == 1) {
			int num = 0;
			FOR (o, 0, 1) {
				int v = tr[0][o], ct = diff[0][o], ns = s + dep[v] + ct, nt = v == n;
				if (v == u && ct == cnt && ns == s && nt == t) num = o;
			}
			if (!num) return "0";
			return "1";
		}
		FOR (w, 0, n) {
			FOR (o, 0, 1) {
				if (tr[w][o] != u) continue;
				int ct = cnt - diff[w][o], ns = s - dep[u] - cnt;
				if (ct < 0 || ns < 0) continue;
				FOR (nt, 0, 1) {
					if ((nt | (u == n)) == t && vis[w][ct][ns][nt] == vis[u][cnt][s][t] - 1) {
						if (o == 0) return dfs(w, ct, ns, nt) + '0';
						else return dfs(w, ct, ns, nt) + '1';
					}
				}
			}
		}
		assert(0);
	}
	int comprss(int u, int cnt, int s, int t) {
		return t + s * 2 + cnt * (k + 1) * 2 + u * (k + 1) * 2 * M;
	}
	void solve() {
		cin >> n >> k >> s;
		s = " " + s;
		FOR (i, 0, n) FOR (j, 0, M - 1) FOR (t, 0, k) vis[i][j][t][0] = vis[i][j][t][1] = inf;
		nxt[1] = 0, dep[1] = 1;
		FOR (i, 2, n) {
			int j = nxt[i - 1];
			while (j && s[j + 1] != s[i]) j = nxt[j];
			if (s[j + 1] == s[i]) ++j;
			nxt[i] = j, dep[i] = dep[j] + 1;
		}
		--dep[n];
		tr[0][s[1] - '0'] = 1, tr[0][!(s[1] - '0')] = 0;
		FOR (i, 1, n) {
			int c = i != n ? s[i + 1] - '0' : 2;
			FOR (o, 0, 1) {
				if (o == c) tr[i][o] = i + 1;
				else tr[i][o] = tr[nxt[i]][o];
			}
		}
		FOR (i, 0, n) {
			FOR (o, 0, 1) {
				diff[i][o] = 0;
				string t = s.substr(1, i) + char(o + '0');
				FOR (j, 1, n) flag[j] = 0;
				int now = i;
				while (now) flag[now] = 1, now = nxt[now];
				flag[0] = 1;
				FOR (len, 0, i) {
					if (!flag[len]) continue;
					if (len == n || o != s[len + 1] - '0') {
						if (len != n && o < s[len + 1] - '0') ++diff[i][o];
					}
				}
			}
		}
		while (SZ(q)) q.pop();
		q.push(0);
		vis[0][0][0][0] = 0;
		int nd, u, cnt, s, t, d, v, add, ns;
		while (SZ(q)) {
			nd = q.front();
			q.pop();
			u = nd / 2 / (k + 1) / M, cnt = (nd / 2 / (k + 1)) % M, s = (nd >> 1) % (k + 1), t = nd & 1;
			d = vis[u][cnt][s][t];
			if (s == k && t) {
				string g = dfs(u, cnt, s, t);
				cout << g << '\n';
				return;
			}
			FOR (o, 0, 1) {
				v = tr[u][o], add = diff[u][o];
				ns = s + add + cnt + dep[v];
				if (ns > k || add + cnt >= M) continue;
				if (vis[v][add + cnt][ns][t | (v == n)] > d + 1) {
					vis[v][add + cnt][ns][t | (v == n)] = d + 1;
					q.push(comprss(v, add + cnt, ns, t | (v == n)));
				}
			}
		}
		cout << "Impossible\n";
	}
}
bool Meb;
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int T; cin >> cid >> T;
	while (T--) lyl::solve();
	// cerr << "Space: " << abs(&Meb - &Mbe) / 1024.0 /1024.0 << "MB\n";
	// cerr << "Time: " << clock() * 1000.0 / CLOCKS_PER_SEC << "ms\n";
	return 0;
}