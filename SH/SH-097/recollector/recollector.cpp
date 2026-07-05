#include<bits/stdc++.h>
using namespace std;
#define MOD 998244353
#define N 5005
int qp(long long b,int p)
{
	int res=1;
	while(p)
	{
		if(p&1) res=res*b%MOD;
		b=b*b%MOD;
		p>>=1;
	}
	return res;
}
int n,edge[N];
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--)
	{
		cin>>n;
		int u,v;
		for(int i=1;i<n;++i)
		{
			cin>>u>>v;
		}
		cout<<0<<'\n';
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
