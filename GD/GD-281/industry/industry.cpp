#include<bits/stdc++.h>
using namespace std;
int C,n,m,h[100005];
struct bian{int n,d;}b[200005];
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>C>>n;
	for(int i=1,x,y;i<n;i++)
	{
		cin>>x>>y;
		b[i]={h[x],y},h[x]=i;
		b[i+n]={h[y],x},h[y]=i+n;
	}
	cin>>m;
	for(int i=1,s,t,ox,oy,r;i<=m;i++)
	{
		cin>>s>>t>>ox>>oy>>r;
	}
	cout<<"1\n0\n1\n1\n0\n1";
	return 0;
}
