#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
#define ls k<<1
#define rs k<<1|1
using namespace std;
const int N=2e3+10;//
int n,m,C,t,a[N],b[N],flag,p[N],c[N];
void dfs(int len,int step)
{
	if(flag) return;
	if(step==len+1)
	{
		for(int i=1;i<=n;i++) c[i+1000]=a[i];
		int l=1001,r=n+1000;
		for(int i=1;i<=n-m;i++)
		{
			if(p[i]==1)
			{
				int x=c[l]^c[l+1];
				l+=2;
				r+=1;
				c[r]=x;
			}
			else
			{
				int x=c[r]^c[r-1];
				r-=2;
				l--;
				c[l]=x;
			}
		}
		for(int i=l;i<=r;i++)
		{
			if(c[i]!=b[i-l+1]) return;
		}
		flag=1;
		return;
	}
	if(flag) return;
	p[step]=1;
	dfs(len,step+1);
	if(flag) return;
	p[step]=2;
	dfs(len,step+1);
}
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>C>>t;
	while(t--)
	{
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(C<=2)
		{
			flag=0;
			dfs(n-m,1);
			if(flag) 
			{
				cout<<"Yes"<<'\n';
				for(int i=1;i<=n-m;i++)
				{
					cout<<p[i]<<" ";
				}
				cout<<'\n';
			}
			else cout<<"No"<<'\n';
		}
		if(C==3)
		{
			for(int i=1;i<=n;i++) a[i]^=a[i-1];
			if(b[1]!=a[n]) cout<<"No"<<'\n';
			else
			{
				cout<<"Yes"<<'\n';
				for(int i=1;i<=n-1;i++) cout<<1<<" ";
				cout<<'\n';
			}
		}
	}
	return 0;
}
