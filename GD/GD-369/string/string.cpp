#include<bits/stdc++.h>
using namespace std;
long long C,T,n,m,a[200100],f[200100],s=0,mo=998244353;
struct jg
{
	long long x,y;
}g[200100];
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	std::ios::sync_with_stdio(0);
	std::cin.tie(0);
	cin>>C>>T;
	for(;T--;)
	{
		cin>>n>>m;
		for(int i=1;i<=n;i++)
		{
			char c;
			cin>>c;
			a[i]=c-'0';
		}
		if(C<=3)
		{
			bool ok=1;
			for(int x=n;x<=15;x++)
			{
				for(int i=0;i<(1<<x);i++)
				{
					long long s=0,ko=0;
					for(int l=0;l<x;l++)
					{
						for(int r=l;r<x;r++)
						{
							if(a[r-l+1]>((i>>r)&1))
							{
								s+=x-r;
							}
							if(a[r-l+1]!=((i>>r)&1))
							{
								break;
							}
							if(r-l+1==n)
							{
								ko=1;
								break;
							}
							s++;
						}
						if(s>m)
						{
							break;
						}
					}
					if(s==m&&ko)
					{
						for(int r=0;r<x;r++)
						{
							cout<<((i>>r)&1);
						}	
						cout<<"\n";
						ok=0;
						break;
					} 
				}
				if(!ok)
				{
					break;
				}
			}
			if(ok)
			{
				cout<<"Impossible\n";
			}
		}
		else if(C<=6)
		{
			for(int i=0;i<=m;i++)
			{
				f[i]=1e18;
			}
			int k=n-1;
			for(int i=n;;i++)
			{
				long long w=(i-k)*k+k*(k+1)/2;
				if(w>m)
				{
					break;
				}
				f[w]=i;
				g[w]={-1,i};
			}
			for(int x=0;x<=m;x++)
			{
				for(int i=1;i<n;i++)
				{
					long long w=i*(i+1)/2;
					if(w>x)
					{
						break;
					}
					if(f[x-w]<1e18&&f[x]>f[x-w]+i+1)
					{
						f[x]=f[x-w]+i+1;
						g[x]={w,i};
					}
						
				}
				for(int i=n;;i++)
				{
					long long w=(i-k)*k+k*(k+1)/2;
					if(w>x)
					{
						break;
					}
					if(f[x-w]<1e18&&f[x]>f[x-w]+i+1)
					{
						f[x]=f[x-w]+i+1;
						g[x]={w,i};
					}
				}
			}
			if(f[m]<1e18)
			{
				for(;m>0;)
				{
					jg v=g[m];
					for(int i=1;i<=v.y;i++)
					{
						cout<<0; 
					}
					if(v.x==-1)
					{
						break;
					}
					cout<<1;
					m-=v.x;
				}
				cout<<'\n';
			}
			else
			{
				cout<<"Impossible\n";
			}
		}
	}
}
