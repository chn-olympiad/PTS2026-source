#include<bits/stdc++.h>
#define ll long long
#define ppc __builtin_popcount
#define PII pair<int,int>
using namespace std;
const int N = 100005;
int c,n,m,up[N];
vector<int>vec[N];
struct node
{
	vector<int>vec;
	int id; 
}p[N],q[N];
int cmp(node a,node b)
{
	int sz = min((int)a.vec.size(),(int)b.vec.size());
//	if (a.vec.size() > 0) cout << a.vec[0] << '\n';
	for (int i = 0; i < sz; i++)
	{
		int u = cmp(p[a.vec[i]],p[b.vec[i]]);
		if (u) return u;
	}
	if (a.vec.size() < b.vec.size()) return 1;
	if (a.vec.size() > b.vec.size()) return -1;
	return 0;
}
bool ccmp(node a,node b)
{
	return cmp(a,b) == -1;
}
bool cccmp(int a,int b)
{
	return ccmp(p[a],p[b]);
}
void dfs(int u,int fa)
{
	up[u] = fa;
	for (int i: vec[u])
	{
		if (i == fa) continue;
		dfs(i,u);
	}
	sort(p[u].vec.begin(),p[u].vec.end(),cccmp);
	for (int i = fa; i; i = up[i])
		p[i].vec.push_back(u);
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin >> c >> n;
	for (int i = 1; i < n; i++)
	{
		int u,v;
		cin >> u >> v;
		vec[u].push_back(v);
		vec[v].push_back(u);
	}
//	cout << lf.size() << '\n';
	cin >> m;
	while (m--)
	{
		int s,t,ox,oy,r;
		cin >> s >> t >> ox >> oy >> r;
		for (int i = 1; i <= n; i++)
		{
			p[i].vec.clear();
			p[i].id = i;
		}
		dfs(s,0);
//	cout << 1 << '\n';
		for (int i = 1; i <= n; i++)
			q[i] = p[i];
		sort(q+1,q+n+1,ccmp);
		int cnt = 1;
		for (int i = 1; i <= n; i++)
		{
			if (q[i].id == t) break;
			if (cmp(q[i],q[i+1]) != 0) cnt = i+1;
		}
		cout << (cnt <= r) << '\n';
	}
	return 0;
}
/*
1
3
1 2
2 3
1
3 1 0 0 2
*/
