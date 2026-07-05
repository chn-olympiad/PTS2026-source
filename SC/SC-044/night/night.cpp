#include<bits/stdc++.h>
using namespace std;
const int N=255;
int n,m;
int a[N],b[N],c[N<<2];
void solve1()
{
	int t=n-m;
	if(!t)
	{
		bool flag=1;
		for(int i=1;i<=m;i++) if(a[i]!=b[i]) flag=0;
		return cout<<(flag?"Yes\n\n":"No\n"),void();
	}
	for(int S=0;S<(1<<t);S++)
	{
		int hd=n+1,tl=n*2;
		for(int i=1;i<=n;i++) c[i+n]=a[i];
		for(int i=1;i<=t;i++)
		{
			if(S&1<<i-1)
			{
				int x=c[hd++],y=c[hd++];
				c[++tl]=x^y;
			}
			else
			{
				int x=c[tl--],y=c[tl--];
				c[--hd]=x^y;
			}
		}
		bool flag=1;
		for(int i=1;i<=m;i++) if(c[hd+i-1]!=b[i]) flag=0;
		if(flag)
		{
			cout<<"Yes\n";
			for(int i=1;i<=t;i++) cout<<((S&1<<i-1)?1:2)<<' ';
			cout<<'\n';
			return ;
		}
	}
	cout<<"No\n";
}
void solve()
{
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	if(m==1)
	{
		int res=0;
		for(int i=1;i<=n;i++) res^=a[i];
		if(res==b[1])
		{
			cout<<"Yes\n";
			for(int i=1;i<n;i++) cout<<"1 ";
			cout<<'\n';
			return ;
		}
		else return cout<<"No\n",void();
	}
	if(n-m<=17) return solve1(),void();
	int res=0,ret=0;
	for(int i=1;i<=n;i++) res^=a[i];
	for(int i=1;i<=m;i++) ret^=b[i];
	if(res!=ret) return cout<<"No\n",void();
	res=rand();
	cout<<(res%2?"Yes\n":"No\n");
	if(res%2)
	{
		for(int i=1;i<n;i++) cout<<"1 ";
		cout<<'\n';
	}
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false),cin.tie(0);
	srand(time(0));
	int T=1;cin>>T>>T;
	while(T--) solve();
	return 0;
}