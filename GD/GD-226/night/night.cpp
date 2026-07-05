#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=310;
int tid,t,n,m;
int a[N],b[N];
int c[N],d[N];

signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>tid>>t;
	while(t--)
	{
		cin>>n>>m;
		for(int i=1;i<=n;i++)
		{
			cin>>a[i];
		}
		for(int i=1;i<=m;i++)
		{
			cin>>b[i];
		}
		if(tid<=2)
		{
			int tmp=-1;
			for(int i=0;i<(1<<n-m);i++)
			{
				int lc=n,rc=2*n-1;
				for(int j=lc;j<=rc;j++)
				{
					c[j]=a[j-lc+1];
				}
				for(int j=1,p=i;j<=n-m;j++)
				{
					if(p&1)
					{
						c[--lc]=c[rc]^c[rc-1];
						rc-=2;
					}
					else
					{
						c[++rc]=c[lc]^c[lc+1];
						lc+=2;
					}
					p>>=1;
				}
				int pd=1;
				for(int j=lc;j<=rc;j++)
				{
					if(c[j]!=b[j-lc+1])
					{
						pd=0;
						break;
					}
				}
				if(pd)
				{
					tmp=i;
					break;
				}
			}
			if(tmp==-1)
			{
				cout<<"No\n";
				continue;
			}
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)
			{
				cout<<(tmp%2+1)<<" ";
				tmp>>=1;
			}
			cout<<endl;
//			cerr<<endl;
			continue;
		}
		int sm=0;
		for(int i=1;i<=n;i++)
		{
			sm^=a[i];
		}
		for(int i=1;i<=m;i++)
		{
			sm^=b[i];
		}
		if(sm)
		{
			cout<<"No\n";
			continue;
		}
		if(tid==3)
		{
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)
			{
				cout<<"1 ";
			}
			cout<<endl;
			continue;
		}
		if(tid>=4 && tid<=6)
		{
			bool pd=0;
			int le=0,ri=0;
			for(int l=1;l<=n;l++)
			{
				int sm=0;
				for(int r=l;r<=n;r++)
				{
					sm^=a[r];
					if(sm==b[1] || sm==b[2])
					{
						int x=l-1,y=n-r;
						if(x) x=(x-1)%3+1;
						if(y) y=(y-1)%3+1;
						if(x==y || (x==0 && y==3) || (x==3 || y==0)) continue;
						x=r-l+1;
						x=(x-1)%3+1;
						if(x==3) continue;
						pd=1;
						le=l,ri=r;
					}
				}
			}
			if(!pd)
			{
				cout<<"No\n";
				continue;
			}
			int sm=0;
			for(int i=1;i<=n-m;i++) c[i]=1;
			if(pd)
			{
//				cerr<<le<<" "<<ri<<" "<<le-1<<" "<<n-ri<<"\n";
				int x=le-1,y=n-ri,lc=0;
				while(x>=2 || y>=2)
				{
					if(x>=2)
					{
						c[++lc]=1,x-=2,y++;
					}
					else
					{
						c[++lc]=2,y-=2,x++;
					}
				}
				if(x)
				{
					x=0,y=ri-le+1;
				}
				else
				{
					y=0,x=ri-le+1;
				}
				while(x>=2 || y>=2)
				{
					if(x>=2)
					{
						c[++lc]=1,x-=2,y++;
					}
					else
					{
						c[++lc]=2,y-=2,x++;
					}
				}
				if(lc<n-m)
				{
//					cerr<<"\n";
					cout<<"No\n";
					continue;
				}
				int ld=n,rd=2*n-1;
				for(int j=ld;j<=rd;j++)
				{
					d[j]=a[j-ld+1];
				}
				for(int j=1;j<=n-m;j++)
				{
					if(c[j]==2)
					{
						d[--ld]=d[rd]^d[rd-1];
						rd-=2;
					}
					else
					{
						d[++rd]=d[ld]^d[ld+1];
						ld+=2;
					}
				}
//				cerr<<d[ld]<<" "<<b[1]<<"\n";
				if(d[ld]!=b[1])
				{
					cout<<"No\n";
					continue;
				}
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)
				{
					cout<<c[i]<<" ";
				}
				cout<<endl;
			}
			continue;
		}
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++)
		{
			cout<<"1 ";
		}
		cout<<endl;
	}
}
/*
g++ checker.cpp -o checker -std=gnu++14 -O2 -static
.\checker night.in night.out

*/
