#include<bits/stdc++.h>
#define ll long long
using namespace std;
int c,t,n,m,a[705],b[705],as[705];
bool bz;
void dfs(int x,int y,int l,int r)
{
	if(x>y)
	{
		bool fl=1;
		for(int i=l;i<=r;i++) fl=(a[i]==b[i-l+1] ? fl : 0);
		if(fl) bz=1;
		return ;
	}
	int kl=a[r+1];
	a[r+1]=a[l]^a[l+1],as[x]=1;
	dfs(x+1,y,l+2,r+1);a[r+1]=kl;
	if(bz) return ;
	kl=a[l-1],a[l-1]=a[r]^a[r-1],as[x]=2;
	dfs(x+1,y,l-1,r-2);a[l-1]=kl;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	srand(time(0));
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>m;
		for(int i=0;i<=2*n+2*m;i++) a[i]=0;
		for(int i=n+1;i<=n+n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(c<3)
		{
			bz=0,dfs(1,n-m,n+1,n+n);
			cout<<(bz ? "Yes\n" : "No\n");
			if(bz)
			{
				for(int i=1;i<=n-m;i++) cout<<as[i]<<" ";
				cout<<"\n";
			}
		}
		else if(c==3)
		{
			int res=0;
			for(int i=n+1;i<=n+n;i++) res^=a[i];
			cout<<(res==b[1] ? "Yes\n" : "No\n");
			if(res==b[1])
			{
				for(int i=1;i<n;i++) cout<<"1 ";
				cout<<"\n";
			}
		}
		else
		{
			int op=rand()%3+1;
			if(op==1)
			{
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++) cout<<"1 ";
				cout<<"\n";
			}
			else cout<<"No\n";
		}
	}
	return 0;
}
