#include<bits/stdc++.h>
using namespace std;
using ll = long long;
constexpr int N = 1e5 + 66;
ll c, n, m, st, en, fs, ft, r, cnt[N], ans;
vector<ll> G[N];

int main()
{
	ios::sync_with_stdio(false);cin.tie(0), cout.tie(0);
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin >> c >> n;
	bool f = 0;
	for(int i = 1;i < n;i ++)
	{
		int x, y;cin >> x >> y;
		G[x].push_back(y), G[y].push_back(x);
		cnt[x] ++, cnt[y] ++;
	}
	ll jh;
	for(int i = 1;i <= n;i ++) if(cnt[i] == n - 1) f = 1, jh = i;
	if(f)
	{
		cin >> m;vector<ll> x, y;
		while(m --)
		{
			ans = 0;
			cin >> st >> en >> fs >> ft >> r;
			x.clear(), y.clear();
			if(fs == 0) x.push_back(st);
			else 
			{
				if(st != jh && en != jh) x.push_back(jh);
				x.push_back(st), x.push_back(en);
			}
			if(ft == 0) y.push_back(en);
			else
			{
				if(st != jh && en != jh) y.push_back(jh);
				y.push_back(st), y.push_back(en);	
			}
			for(auto p : x)
				for(auto pp : y)
				{
					if(p == pp) ans ++;
					else if((p == jh || pp == jh) && r >= 2) ans ++;
					else if(r >= 3) ans ++;
				}
			cout << ans << '\n';
		}	
	}
	return 0;
}
/*
37632 91744 1 1 5
29397 84653 1 1 1

*/
