#include <bits/extc++.h>
#define int long long
using namespace std;

constexpr int MAXN = 1e5 + 5;
int Case;
int n,m,deg[MAXN],s,t,oX,oY,r;
inline int F(int x,int y,int root)
{
	if(x == root)
		return (y != x) + 1;
	else
		return ((y == x) ? 1 : ((y == root) ? 2 : 3));
}
signed main()
{
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin >> Case;
	if(Case == 1)
	{
		cin >> n;
		for(int i = 1,u,v;i < n;i++)
		{
			cin >> u >> v;
			++deg[u],++deg[v];
		}
		int root = max_element(deg + 1,deg + n + 1) - deg;
		cin >> m;
		while(m--)
		{
			cin >> s >> t >> oX >> oY >> r;
			vector<int> A,B;
			if(oX)
			{
				if(s == root && t == root)
					A = vector<int>{s};
				else if(s == root || t == root)
					A = vector<int>{s,t};
				else
					A = vector<int>{s,root,t};
			}
			else
				A = vector<int>{s};
			if(oY)
			{
				if(s == root && t == root)
					B = vector<int>{s};
				else if(s == root || t == root)
					B = vector<int>{s,t};
				else
					B = vector<int>{s,root,t};
			}
			else
				B = vector<int>{t};
			int ans = 0;
			for(int x : A)
			{
				for(int y : B)
					ans += (F(x,y,root) <= r);
			}
			cout << ans << '\n';
		}
	}
}

// 4pts