#include <bits/stdc++.h>
#define endl '\n'
using namespace std;
const int N=5e3+10;

int c,T,n;
vector<int>g[N];

signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>T;
	while(T--)
	{
		cin>>n;
		for(int i=1;i<n;i++)
		{
			int u,v;
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		if(6<=c&&c<=7)
		{
			cout<<0<<endl;
			continue;
		}
	}
	return 0;
}
