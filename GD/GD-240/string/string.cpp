#include <bits/stdc++.h>
#define rep(i,j,k) for (int i = (j); i <= (k); i++)
#define rrep(i,j,k) for (int i = (j); i >= (k); i--)
#define fi first
#define se second
using namespace std;
using ll = long long;
using pii = pair<int, int>;

int ch[305][2], E[305], pp[305], fail[305];
short dp[2005][305][305][2];
struct bt {
	short i, p, e, v;
};
bt *b = new bt[2005*305*305*2];
int ipt, cnt;
string s;

void build() {
	queue<int> q;
	rep(i, 0, 1) {
		if (ch[0][i]) q.push(ch[0][i]);
	}
	while (!q.empty()) {
		int u = q.front();
		q.pop();
		rep(i, 0, 1) {
			if (ch[u][i]) {
				fail[ch[u][i]] = ch[fail[u]][i];
				q.push(ch[u][i]);
			} else {
				ch[u][i] = ch[fail[u]][i];
			}
		}
		E[u] += E[fail[u]];
		pp[u] += pp[fail[u]];
	}
}
void solve() {
	cnt = ipt = 0;
	memset(ch, 0, sizeof ch);
	memset(E, 0, sizeof E);
	memset(pp, 0, sizeof pp);
	memset(fail, 0, sizeof fail);
	memset(dp, 0x3f, sizeof dp);
	
	int n, k;
	cin >> n >> k;
	cin >> s;
	s = '#' + s;
	
	int c = 0;
	rep(i, 1, n) {
		if (s[i] == '1') {
			ch[c][1] = ++cnt;
			ch[c][0] = ++cnt;
			E[ch[c][0]] ++;
			c = ch[c][1];
		} else {
			ch[c][0] = ++cnt;
			c = ch[c][0];
		}
		if (i == n) {
			ipt = c;
		} else {
			pp[c]++;
		}
	}
	build();
	
	dp[0][0][0][0] = 0;
	rep(i, 0, k-1) rep(v, 0, 1) rrep(p, cnt, 0) rep(e, 0, min(i, 300)) {
		if (dp[i][p][e][v] > 2*k) continue;
		rep(w, 0, 1) {
			int np = ch[p][w];
			int ne = e + E[np];
			int ni = i + ne + pp[np];
			int nv = v || (np == ipt);
			if (ni > k || ne > 300) continue; 
			if (dp[ni][np][ne][nv] > dp[i][p][e][v] + 1) {
				dp[ni][np][ne][nv] = dp[i][p][e][v] + 1;
				b[ni*305*305*2 + np*305*2 + ne*2 + nv] = {(short)i, (short)p, (short)e, (short)((v << 1) | (w))};
			}
		}
	}
	int ans = 16191;
	bt cur;
	rep(p, 0, cnt) rep(e, 0, min(k, 300)) {
		if (dp[k][p][e][1] < ans) {
			ans = dp[k][p][e][1];
			cur = b[k*305*305*2 + p*305*2 + e*2 + 1];
		}
	}
	if (ans == 16191) {
		cout << "Impossible" << endl;
		return;
	}
	string pr;
	while (true) {
		int v = (cur.v >> 1), w = cur.v & 1;
		if (!(cur.i || cur.p || cur.e || v)) break;
		pr += (char)('0' + w);
		cur = b[cur.i*305*305*2 + cur.p*305*2 + cur.e*2 + v];
	}
	pr += (char)('0' + ((cur.v) & 1));
	reverse(pr.begin(), pr.end());
	cout << pr << endl;
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	int c, T;
	cin >> c >> T;
	while (T--) {
		solve();
	}
}
