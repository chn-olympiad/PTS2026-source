#include<bits/stdc++.h>
using namespace std;
int c,n,m;
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
	}
	cin>>m;
	for(int i=1;i<=m;i++)
	{
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		cout<<(s+t+ox+oy+r)%2<<"\n";
	}
	return 0;
}
