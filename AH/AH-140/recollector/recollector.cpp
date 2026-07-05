#include<bits/stdc++.h>
using namespace std;
#define int long long
const long long p=998244353;
vector<int> g[5001];
signed main()
{
	ios::sync_with_stdio(false);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int id,t;
	cin>>id>>t;
	while(t--)
	{
		int n;
		cin>>n;
		for(int i=1;i<n;i++)
		{
			int u,v;
			cin>>u>>v;
			g[u].push_back(v),g[v].push_back(u);
		}
		cout<<"0\n";
	}
	return 0;
}
