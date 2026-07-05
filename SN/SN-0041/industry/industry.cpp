#include<bits/stdc++.h>
using namespace std;
int c,m,n,f[100005],ans;
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	if(c==1)
	{
		int fa;
		for(int i=1,u,v,x,y;i<=n-1;i++)
		{
			if(i==2) 
			{
				cin>>x>>y;
				if(x==u) fa=u;
				else fa=v;
				continue;
			}
			cin>>u>>v;
		}
		cin>>m;
		for(int i=1;i<=m;i++)
		{
			ans=0;
			memset(f,0,sizeof(f));
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(s==t)
			{
				if(n+1<=r) cout<<1<<endl;
				else cout<<0<<endl;
				continue;
			}	
			if(s!=fa)
			{
				f[s]=n-1;
				f[fa]=n-2;
				for(int i=1;i<=n;i++)
					if(i!=s&&i!=fa) f[i]=n-3;
			}
			if(s==fa)
			{
				f[s]=n-1;
				for(int i=1;i<=n;i++)
					if(i!=s) f[i]=n-2;
			} 
			//cout<<n-f[s]<<" "<<n-f[fa]<<" "<<n-f[t]<<endl;
			if(n-f[t]<=r) ans++;
			if(oy==1)
			{
				if(n-f[s]<=r) ans++;
				if(n-f[fa]<=r&&fa!=s) ans++;
			}
			if(ox==1)
			{
				if(s!=fa&&t!=fa)
				{
					ans=ans*2;
					if(r==n) ans+=2;
				} 
				else ans*=2;
			}
			cout<<ans<<endl;
		}
	}
	return 0;
}
