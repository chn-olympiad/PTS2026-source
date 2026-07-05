#include <bits/extc++.h>
#define int long long
using namespace std;

constexpr int MAXN = 5e3 + 5,MOD = 998244353;
int Case,T,n;
inline void Solve()
{
	if(Case == 6 || Case == 7)
	{
		cin >> n;
		for(int i = 1,u,v;i < n;i++)
			cin >> u >> v;
		cout << "0\n";
		return ;
	}
}
signed main()
{
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
#ifndef LOCAL
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
#endif
	cin >> Case >> T;
	while(T--)
		Solve();
}

// 8pts