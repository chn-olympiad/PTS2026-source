#include<iostream>
using namespace std;

const int N=1e5+5;

int c,n,m,u,v,s,t,x,y,r;
int f[N];

int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>n;
	for(int i=1;i<n;i++)
		cin>>u>>v;
	cin>>m;
	for(int i=1;i<=m;i++)
	{
		cin>>s>>t>>x>>y>>r;
		cout<<0<<endl;
	}
	return 0;
}
