#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=a;i<=b;i++)
int a[200010],b[200010];
int c,t;
int n,m;
bool flg=0;
int cc[200010];
int tp1[200010],tp2[200010];
int ans[200010];
void dfs(int x)
{
	if(flg==1) return;
	if(x>n-m)
	{
		rep(i,1,n) tp1[i]=tp2[i]=a[i];
		int nl=n;
		rep(j,1,n-m)
		{
			if(cc[j]==1)
			{
				rep(i,3,nl) tp1[i-2]=tp2[i];
				tp1[nl-1]=(tp2[1]^tp2[2]);
			}
			else
			{
				rep(i,2,nl-1) tp1[i]=tp2[i-1];
				tp1[1]=tp2[nl]^tp2[nl-1];
			}
			--nl;
			rep(i,1,n) tp2[i]=tp1[i];
		}
		bool fg=0;
		rep(i,1,m) if(tp1[i]!=b[i]) fg=1;
		if(fg) return;
		else 
		{
			flg=1;
			rep(i,1,n) ans[i]=cc[i];
		}
		return;
	}
	cc[x]=1;dfs(x+1);
	cc[x]=2;dfs(x+1);
}
int main()
{
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>m;
		rep(i,1,n) cin>>a[i];
		rep(i,1,m) cin>>b[i];
		flg=0;
		if(c>=1&&c<=2)
		{
			dfs(1);
			if(flg) 
			{
				cout<<"Yes\n";
				rep(i,1,n-m) cout<<ans[i]<<' ';
				cout<<'\n';
			}
			else cout<<"No\n";
		}
		else 
		{
			int p=1;
			rep(i,1,n) p^=a[i];
			int q=1;
			rep(i,1,m) q^=b[i];
			if(p==q)
			{
				cout<<"Yes\n";
				rep(i,1,n-m) cout<<1<<' ';
				cout<<'\n';
			}
			else cout<<"No\n";
		}
	}
}
