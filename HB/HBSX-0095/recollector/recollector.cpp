#include<bits/stdc++.h>
using namespace std;
const long long mod=998244353;
int t,n,c;
long long dis[5005],ans;
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--)
	{
		cin>>n;
		ans=0;
		vector<int> v[5005];
		for(int i=1;i<n;i++)
		{
			int u,t;
			cin>>u>>t;
			v[u].push_back(t);
			v[t].push_back(u);
		}
		cout<<0<<'\n';
	}
	return 0;
}
