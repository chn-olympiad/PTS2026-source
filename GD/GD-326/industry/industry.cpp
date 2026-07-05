#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
#define int long long
#define endl '\n'

const int N = 1e5 + 10,M = 21;
vector <int> v[N];
int n,m,cid,f[N][M],d[N];

inline int query_point(int root,int y,int r,int rt)
{
	if (root == y) return (1 <= r);
	if (root == rt) return (2 <= r);
	if (y == rt) return (2 <= r);
	return (3 <= r);
//	else if (y == rt) return 
}

inline void subtask1()
{
	cin >> m;
	int root;
	for(int i = 1;i <= n;i ++)
		if (v[i].size() == n - 1) root = i;
	for(int _ = 1;_ <= m;_ ++)
	{
		int s,t,ox,oy,r;
		cin >> s >> t >> ox >> oy >> r;
//		cout << "Qwerwr" << _ << endl;
//		if (_ == 265) 
//			cout << root << ' ' << s << ' ' << t << ' ' << ox << ' ' << oy << ' ' << r << endl;
		vector <int> px,py;
		px.clear(),py.clear();
		px.push_back(s);
		py.push_back(t);
		if (ox == 1)
		{
			if (s != t) px.push_back(t);
			if (s != root && t != root) px.push_back(root);
		 } 
		if (oy == 1)
		{
			if (s != t) py.push_back(s);
			if (s != root && t != root) py.push_back(root);
		}
		int res = 0;
		for(int i = 0;i < px.size();i ++)
			for(int j = 0;j < py.size();j ++)
				res += query_point(px[i],py[j],r,root);
		cout << res << endl;
	}
}

inline void dfs(int x,int fa)
{
//	cout << "qwerr " << f[x][0] << endl;
	for(int j = 1;j < M;j ++) 
		f[x][j] = f[f[x][j - 1]][j - 1];
	for(int i = 0;i < v[x].size();i ++)
	{
		int g = v[x][i];
		if (g == fa) continue;
		d[g] = d[x] + 1;
		f[g][0] = x;
		dfs(g,x);
	}
}

inline int lca(int x,int y)
{
	if (d[x] > d[y]) swap(x,y); 
	for(int i = M - 1;i >= 0;i --)
		if (d[f[y][i]] >= d[x]) y = f[y][i];
	if (x == y) return x;
	for(int i = M - 1;i >= 0;i --)
		if (f[x][i] != f[y][i]) x = f[x][i],y = f[y][i];
	return f[x][0];
}

inline int dist(int x,int y)
{ return d[x] + d[y] - 2 * d[lca(x,y)] + 1; }

inline void get_bz(int root)
{
	dfs(root,0);
//	for(int i = 1;i <= n;i ++)
//		for(int j = 0;j < M;j ++)
//			cout << f[i][j] << ' '; 
//	cout << endl;
//	cout << "qwerqwrer" << endl;
//	cout << "qwerqwrer" << endl;
//	cout << "qwerqwrer" << endl;
//	cout << "qwerqwrer" << endl;
//	cout << "qwerqwrer" << endl;
//	cout << "qwerqwrer" << endl;
//	cout << "qwerqwrer" << endl;
	
}

inline void subtask2()
{
	int root;
	for(int i = 1;i <= n;i ++)
		if (v[i].size() == n - 1) root = i;
	get_bz(root);
	cin >> m;
	while (m --)
	{
		int s,t,ox,oy,r;
		cin >> s >> t >> ox >> oy >> r;
		if (ox == 0 && oy == 0)
		{
			if (s == t) cout << 1 << endl;
			else cout << 0 << endl;	
		}
		else if (ox + oy == 1) cout << 1 << endl;
		else cout << dist(s,t) << endl;
	}
}

signed main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin >> cid >> n;
	for(int i = 1;i < n;i ++)
	{
		int x,y;
		cin >> x >> y;
		v[x].push_back(y);
		v[y].push_back(x);
	}
	if (cid == 1)
	{
//		cout << "dfgn" << endl;
		subtask1(); 
		return 0;
	}
	else if (cid == 2)
	{
		subtask2();
		return 0;
	}
	return 0;
}
/*
1
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2

*/ 











