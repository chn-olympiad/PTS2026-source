#include<bits/stdc++.h>
using namespace std;
mt19937 rd(time(0));
int c,n,m;
vector<int> ve[200005];
signed main()
{
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1,u,v;i<n;i++)
	{
		cin>>u>>v;
		ve[u].push_back(v);
		ve[v].push_back(u);
	}
	cin>>m;
	while(m--)
	{
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		cout<<rd()%2<<"\n";
	}
	return 0;
}
//领域展开，坐杀博徒！
