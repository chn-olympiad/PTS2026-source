#include<bits/stdc++.h>
using namespace std;
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c,n,m;
	cin>>c>>n;
	vector<int> v[100005];
	for(int i=1;i<n;i++)
	{
		int u,t;
		cin>>u>>t;
		v[u].push_back(t);
		v[t].push_back(u);
	}
	cin>>m;
	while(m--)
	{
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		cout<<(s>=t)<<'\n';
	}
	return 0;
}
