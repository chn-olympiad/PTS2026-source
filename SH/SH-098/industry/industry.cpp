#include <bits/stdc++.h>
using namespace std;
#define N 100010
int a[N],b[N],d[N];
int main ()
{
//	ios::sync_with_stdio(false);
//	cin.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int cc,n,tt,x=1;
	cin>>cc>>n;
	for(int i=1;i<=n-1;i++)
	{
		int u,v;
		cin>>u>>v;
		d[u]++;
		d[v]++;
		if(d[u]>=2) x=u;
		if(d[v]>=2) x=v;
	}
	cin>>tt;
	while(tt--)
	{
		int s,t,ox,oy,r,cx=0,cy=0,ans=0;
		cin>>s>>t>>ox>>oy>>r;
		if(ox==0) a[++cx]=s;
		else
		{
			if(s==t) a[++cx]=s;
			else
			{
				a[++cx]=s;
				a[++cx]=t;
				if(s!=x&&t!=x) a[++cx]=x;
			}
		}
		if(oy==0) b[++cy]=t;
		else
		{
			if(s==t) b[++cy]=t;
			else
			{
				b[++cy]=s;
				b[++cy]=t;
				if(s!=x&&t!=x) b[++cy]=x;
			}
		}
		for(int i=1;i<=cx;i++)
		{
			for(int j=1;j<=cy;j++)
			{
				int f;
				if(a[i]==x&&b[j]==x) f=1;
				else if(a[i]==x&&b[j]!=x) f=2;
				else if(a[i]!=x&&b[j]==x) f=2;
				else if(a[i]==b[j]) f=1;
				else f=3;
				if(f<=r) ans++;
			}
		}
		cout<<ans<<'\n';
	}
	return 0;
}
//4
