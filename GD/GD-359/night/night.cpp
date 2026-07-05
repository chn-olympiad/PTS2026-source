#include<bits/stdc++.h>
using namespace std;
const int N=1e3+10;
int id,T,n,m,a[N],b[N],c[N];
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	cin>>id>>T;
	while(T--)
	{
		cin>>n>>m;
		for(int i=1; i<=n; i++)cin>>a[i];
		for(int i=1; i<=m; i++)cin>>b[i];
		if(n==m)
		{
			bool flag=1;
			for(int i=1; i<=n; i++)
				if(a[i]!=b[i])flag=0;
			if(flag)cout<<"Yes\n\n";
			else cout<<"No\n";
		}
		else if(id<=2)
		{
			bool flag=0;
			for(int i=0; i<(1<<(n-m)); i++)
			{
				int l=n+1,r=n+n;
				for(int j=l; j<=r; j++)c[j]=a[j-n];
				for(int j=0; j<n-m; j++)
				{
					if((i>>j)&1)c[--l]=(c[r]^c[r-1]),r-=2;
					else c[++r]=(c[l]^c[l+1]),l+=2;
				}
				bool k=1;
				for(int j=l; j<=r; j++)
					if(c[j]!=b[j-l+1]){k=0;break;}
				if(k)
				{
					cout<<"Yes\n";
					for(int j=0; j<n-m; j++)cout<<((i>>j)&1)+1<<' ';
					cout<<'\n';
					flag=1;
					break;
				}
			}
			if(!flag)cout<<"No\n";
		}
		else if(m==1)
		{
			int res=0;
			for(int i=1; i<=n; i++)res^=a[i];
			if(res==b[1])
			{
				cout<<"Yes\n";
				for(int i=1; i<n; i++)cout<<1<<' ';
				cout<<'\n';
			}
			else cout<<"No\n";
		}
		else cout<<"No\n";
	}
	return 0;
}
