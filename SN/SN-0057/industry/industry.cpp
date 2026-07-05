//xianshitieyizhongxue wangzhengqinghe 13891989834 chusan
#include<bits/stdc++.h>
#define fir first
#define sec second
#define mkp make_pair
#define ll long long
#define inf 1000000010
#define infll 4000000000000000010ll
#define maxn 100000
using namespace std;
int byx, aqx, n, q, F[maxn + 10][25], D[maxn + 10]; vector<int> V[maxn + 10]; 
int R[2010][2010]; string S[2010][2010];
int cal_lca(int u, int v)
{
	if (D[u] < D[v]) swap(u, v);
	for (int d = 20;d >= 0;d--) if (D[F[u][d]] >= D[v]) u = F[u][d];
	if (u == v) return u;
	for (int d = 20;d >= 0;d--) if (F[u][d] != F[v][d]) u = F[u][d], v = F[v][d];
	return F[u][0];
}
int cal_dis(int u, int v)
{
	return D[u] + D[v] - 2 * D[cal_lca(u, v)];
}
void get_tree(int id, int fa)
{
	F[id][0] = fa; D[id] = D[fa] + 1;
	for (int d = 1;d <= 20;d++) F[id][d] = F[F[id][d - 1]][d - 1];
	for (int i:V[id]) if (i != fa) get_tree(i, id);
}
void get_s(int id, int fa, int rt)
{
	vector<string> vec;
	for (int i:V[id])
	{
		if (i == fa) continue;
		get_s(i, id, rt); vec.push_back(S[rt][i]);
	}
	sort(vec.begin(), vec.end());
	S[rt][id] = "(";
	for (string s:vec) S[rt][id] += s;
	S[rt][id] += ")";
}
void init()
{
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
}
void solve()
{
	cin >> n;
	for (int i = 1;i < n;i++)
	{
		int u, v; cin >> u >> v;
		V[u].push_back(v); V[v].push_back(u);
	}
	if (byx == 2)
	{
		get_tree(1, 0);	
		cin >> q;
		while (q--)
		{
			int s, t, o1, o2, r; cin >> s >> t >> o1 >> o2 >> r;
			if (!o1 && !o2) cout << (s == t) << "\n";
			else if (!o1 && o2) cout << "1\n";
			else if (o1 && !o2) cout << "1\n";
			else cout << cal_dis(s, t) + 1 << "\n";
		}
		return;
	}
	for (int i = 1;i <= n;i++) 
	{
		get_s(i, 0, i);
		for (int j = 1;j <= n;j++)
		{
			R[i][j] = 1;
			for (int k = 1;k <= n;k++) if (S[i][k] < S[i][j]) R[i][j]++;
		}
	}
	cin >> q;
	while (q--)
	{
		int s, t, o1, o2, r; cin >> s >> t >> o1 >> o2 >> r;
		cout << (R[s][t] <= r) << "\n";
	}
}
int main()
{
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout); 
	init();
	cin >> byx; aqx = 1;
	while (aqx--) solve();
	return 0;
}
