# include <bits/stdc++.h>
using namespace std;
const int MAXN = 2e2 + 10, MAXM = 3e3 + 10, MAXK = 1e7 + 30, PR = 1e7 + 19;
int T, n, k, nxt[MAXN], dep[MAXN], nn[MAXN][2];
string s;
struct node {
	int pos, flag, s, t;
	node () {
		pos = flag = s = t = -1;
	}
	node (int a, int b, int c, int d) {
		pos = a, flag = b, s = c, t = d;
	}
}sta[MAXK];
int pre[MAXK];
bool operator == (node A, node B) {
	return (A.pos == B.pos && A.flag == B.flag && A.s == B.s  && A.t == B.t);
}
bool operator != (node A, node B) {
	return !(A == B);
}
int f[MAXK], v[MAXK], vis[MAXK];
vector <int> vec;
int hah(node A) {
	auto [pos, flag, s, t] = A;
	long long tmp = 1ll * pos * 2 * 100000000 + 1ll * flag * 100000000 + 1ll * s * 10000 + t;
	// cout << tmp << endl ;
	tmp %= PR;
	while (vis[tmp] && sta[tmp] != A) {
		tmp = (tmp + 1);
		if( tmp == PR) tmp = 0;
	}
	if (!vis[tmp]) {
		sta[tmp] = A;
		vis[tmp] = 1;
		vec.push_back(tmp);
	}
	return tmp;
}
void solve() {
	for (int i : vec) {
		sta[i] = node();
		f[i] = 1e9;
		v[i] = 0, vis[i] = 0;
	}
	vec.clear();
	cin >> n >> k;
	cin >> s;
	s = "*" + s;
	nxt[1] = 0;
	for (int i = 2, j = 0; i <= n; i++) {
		while (j && s[j + 1] != s[i]) j = nxt[j];
		if (s[j + 1] == s[i]) j++;
		nxt[i] = j;
	}
	memset(nn, 0, sizeof nn);
	for (int i = 0; i < n; i++) {
		int tmp = i;
		for (int j = 0; j < 2; j++) {
			tmp = i;
			while (tmp && s[tmp + 1] - 48 != j) tmp = nxt[tmp];
			if (s[tmp + 1] - 48 == j) tmp++;
			nn[i][j] = tmp;
		}
	}
	// cout << nn[1][1] << endl ;
	// return ;
	dep[0] = 0;
	for (int i = 1; i <= n; i++) {
		dep[i] = dep[nxt[i]] + 1;
	}
	int S = hah((node){0, 0, 0, 0});
	f[S] = 0;
	queue< int> q;
	q.push(S);
	// return ;
	int cnt = 0;
	while(!q.empty()) {
		int u = q.front();
		q.pop();
		// cout << sta[u].pos << " " << sta[u].flag << " " << sta[u].s << " " << sta[u].t << " " << f[u] << endl ;
		// cnt++;
		// if (cnt > 1000000) {
		//     cout << "Impossible" << endl ;
		//     return ;
		// }
		if (sta[u].s == k && sta[u].flag) {
			vector <int> ans;
			int t = u;
			while (t != S) {
				ans.push_back(v[t]);
				t = pre[t];
			}
			for (int i = ans.size() - 1; i >= 0; i--) cout << ans[i] ;
			cout << endl ;
			return;
		}
		if (sta[u].s + sta[u].t > k) continue;
		cnt++;
		if (cnt > 20000000) {
			cout << "Impossible" << endl ;
			return ;
		}
		// assert(sta[u].pos != n);
		for (int i = 0; i < 2; i++) {
			node to = sta[u];
			int npos = nn[to.pos][i];
			// assert(npos != nn[to.pos][i]);
			// cout << to.pos << " " << i << " " << npos << " " << nn[to.pos][i] << endl ;
			// assert(npos == nn[to.pos][i]);
			int cnt = dep[to.pos] - dep[npos] + 1;
			if (i == 0) to.t += cnt;
			if (npos == n) to.flag = 1, npos = nxt[npos];
			to.s += dep[npos];
			to.s += to.t;
			to.pos = npos;
			if (to.s > k) continue;
			int id = hah(to);
			if (f[id] > f[u] + 1) f[id] = f[u] + 1, pre[id] = u, v[id] = i, q.push(id);
		}
	}
			cout << "Impossible" << endl ;
}
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> T >> T;
	memset(f, 0x3f, sizeof f);
	while (T--) {
		solve();
	}
	return 0;
}