#include<bits/stdc++.h>
# define rep(i, j, k) for (int i = j; i <= k; ++i)
# define per(i, j, k) for (int i = j; i >= k; --i)
# define N 202
# define K 3002
using namespace std;

int c, T, n, k;
string s;
int pre[N][N];
int fail[N], nxt[N][2], jie[N][2], pl[N][2], nw[N][2];
short dp[N][81][K][2];
struct node
{
	short plc, la, now;
	bool ok, dir;
	int lst;
} stk[100000005];
int l, r;
void calc(string t, int pos, int to, int jie)
{
	nw[pos][to] = pl[pos][to] = 0;
	int sz = t.size();
	t = ' ' + t;
	rep(i, 1, jie)
	{
		int stat = 2;
		rep(j, i, sz)
		{
			if (stat == 2 && s[j - i + 1] != t[j]) stat = (s[j - i + 1] < t[j]);
			if (j - i + 1 == n && stat == 2) stat = 1;
			if (stat != 1) ++nw[pos][to];
		}
		if (!stat) ++pl[pos][to];
	}
}
# define dp(x) dp[x.plc][x.la][x.now][x.ok]
bool opt[100005];
int ccb;
void print(int pos)
{
	ccb = 0;
	while (pos > 1)
	{
		opt[++ccb] = stk[pos].dir, pos = stk[pos].lst;
	}
	per(i, ccb, 1) cout << opt[i];
	cout << '\n';
}
bool solve()
{
	memset(dp, -1, sizeof(dp));
	stk[l = r = 1] = {0, 0, 0, 0, 0, 0}, dp[0][0][0][0] = 0;
	while (l <= r)
	{
		node nd = stk[l++];
		// cerr << nd.plc << ' ' << nd.la << ' ' << nd.now << ' ' << nd.ok << ' ' << dp(nd) << endl;
		if (nd.now + pre[1][nd.plc] == k && nd.ok) {print(l - 1); return true;}
		rep(p, 0, 1)
		{
			node to = nd;
			to.lst = l - 1;
			to.dir = p;
			to.now += to.la + nw[nd.plc][p];
			to.la += pl[nd.plc][p];
			to.plc = nxt[nd.plc][p];
			if (to.plc == n) to.ok = 1;
			// cerr << "TO" << to.plc << ' ' << to.la << ' ' << to.now << ' ' << to.ok << ' ' << dp(to) << endl;
			if (to.la >= 80 || to.now > k || dp(to) != -1) continue;
			dp(to) = dp(nd) + 1;
			stk[++r] = to;
		}
	}
	return false;
}
signed main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(false); cin.tie(0), cout.tie(0);
	cin >> c >> T;
	while (T--)
	{
		cin >> n >> k >> s;
		memset(pre, 0, sizeof(pre));
		rep(j, 1, n) per(i, j, 1) pre[i][j] = pre[i + 1][j] + pre[i][j - 1] - pre[i + 1][j - 1] + (s.substr(i - 1, j - i + 1) < s);
		// rep(i, 1, n) cerr << pre[1][i] << ' '; cerr << endl;
		s = ' ' + s + ' ';
		fail[1] = 0;
		rep(i, 2, n)
		{
			fail[i] = fail[i - 1];
			while (fail[i] && s[fail[i] + 1] != s[i]) fail[i] = fail[fail[i]];
			fail[i] = (s[fail[i] + 1] == s[i] ? fail[i] + 1 : 0);
		}
		rep(i, 0, n) rep(p, 0, 1)
		{
			nxt[i][p] = i; while (nxt[i][p] && s[nxt[i][p] + 1] != p + '0') nxt[i][p] = fail[nxt[i][p]];
			nxt[i][p] = (s[nxt[i][p] + 1] == p + '0' ? nxt[i][p] + 1 : 0);
			jie[i][p] = i + 1 - nxt[i][p];
			calc(s.substr(1, i) + (char) (p + '0'), i, p, jie[i][p]);
			// cerr << "OKOKOK" << i << ' ' << p << ' ' << nxt[i][p] << ' ' << pl[i][p] << ' ' << nw[i][p] << endl;
		}
		if (!solve()) cout << "Impossible\n";
	}
	return 0;
}