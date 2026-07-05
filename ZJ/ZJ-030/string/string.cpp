#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=3e3+10;
int c,t,n,k,m,mn,ans[N],a[N],b[N],f[N][2],f1[N][2],f2[N][2];
void dfs(int x)
{
	if(x>n)
	{
		// cout<<"in\n";
		// for(int i=1;i<x;i++)
		// {
		// 	cout<<b[i];
		// }
		// cout<<"\n";
		int s=0,flg=0;
		for(int i=1;i<x;i++)
		{
			for(int j=i;j<x&&j-i+1<=n;j++)
			{
				if(b[j]>a[j-i+1])
				{
					break;
				}else if(b[j]<a[j-i+1])
				{
					s+=x-j;
					break;
				}
				s+=(j-i+1<n? 1:0);
				if(j-i+1==n)
				{
					flg=1;
				}
			}
		}
		// cout<<s<<"\n";
		if(s==k&&flg==1&&x-1<mn)
		{
			// cout<<"in"<<" "<<x-1<<"\n";
			mn=x-1;
			for(int i=1;i<x;i++)
			{
				ans[i]=b[i];
			}
			return;
		}
		if(s>=k)
		{
			return;
		}
	}
	if(x>mn||x>m)
	{
		return;
	}
	b[x]=0;
	dfs(x+1);
	b[x]=1;
	dfs(x+1);
}
int calc(int x,int y)
{
	if(x<=y)
	{
		return (x+1)*x/2;
	}else
	{
		return (x*2-y+1)*y/2;
	}
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	char ch;
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>k;
		for(int i=1;i<=n;i++)
		{
			cin>>ch;
			a[i]=(ch=='0'? 0:1);
		}
		if(c<=3)
		{
			m=15;
			mn=1e8;
			dfs(1);
			if(mn==100000000)
			{
				cout<<"Impossible\n";
			}else
			{
				for(int i=1;i<=mn;i++)
				{
					cout<<ans[i];
				}
				cout<<"\n";
			}
			continue;
		}
		if(c<=6)
		{
			f[0][1]=1e8;f[0][0]=0;
			for(int i=1;i<=k;i++)
			{
				f[i][1]=f[i][0]=1e8;
				for(int j=1;calc(j,n-1)<=i;j++)
				{
					if(calc(j,n-1)<i)
					{
						if(f[i-calc(j,n-1)][0]+1+j<f[i][0])
						{
							f1[i][0]=i-calc(j,n-1);
							f2[i][0]=0;
							f[i][0]=f[i-calc(j,n-1)][0]+1+j;
						}
						if(f[i-calc(j,n-1)][1]+1+j<f[i][1])
						{
							f1[i][1]=i-calc(j,n-1);
							f2[i][1]=1;
							f[i][1]=f[i-calc(j,n-1)][1]+1+j;
						}
						if(j>=n)
						{
							if(f[i-calc(j,n-1)][0]+1+j<f[i][1])
							{
								f1[i][1]=i-calc(j,n-1);
								f2[i][1]=0;
								f[i][1]=f[i-calc(j,n-1)][0]+1+j;
							}
						}
					}else
					{
						if(f[i-calc(j,n-1)][0]+j<f[i][0])
						{
							f1[i][0]=i-calc(j,n-1);
							f2[i][0]=0;
							f[i][0]=f[i-calc(j,n-1)][0]+j;
						}
						if(f[i-calc(j,n-1)][1]+j<f[i][1])
						{
							f1[i][1]=i-calc(j,n-1);
							f2[i][1]=1;
							f[i][1]=f[i-calc(j,n-1)][1]+j;
						}
						if(j>=n)
						{
							if(f[i-calc(j,n-1)][0]+j<f[i][1])
							{
								f1[i][1]=i-calc(j,n-1);
								f2[i][1]=0;
								f[i][1]=f[i-calc(j,n-1)][0]+j;
							}
						}
					}
				}
			}
			if(f[k][1]==100000000)
			{
				cout<<"Impossible\n";
			}else
			{
				mn=0;
				int x=f1[k][1],y=f2[k][1],lx=k,ly=1;
				while(x!=0)
				{
					b[++mn]=f[lx][ly]-f[x][y]-1;
					lx=x;ly=y;
					x=f1[lx][ly];y=f2[lx][ly];
				}
				b[++mn]=f[lx][ly]-f[x][y];
				for(int i=1;i<mn;i++)
				{
					for(int j=1;j<=b[i];j++)
					{
						cout<<0;
					}
					cout<<1;
				}
				for(int i=1;i<=b[mn];i++)
				{
					cout<<0;
				}
				cout<<"\n";
			}
			continue;
		}
		cout<<"Impossible\n";
	}
}