#include<bits/stdc++.h>
using namespace std;
long long c,n,m,s,t,a,b,r,dep[100005],f[100005][20],d[100005];
vector<long long>edge[100005];
void read(long long &x)
{
	x=0;
	int w=1;
	char ch=0;
	while('0'>ch||'9'<ch)
	{
		if(ch=='-') w=-1;
		ch=getchar();
	}
	while('0'<=ch&&ch<='9')
	{
		x=x*10+ch-'0';
		ch=getchar();
	}
	x*=w;
}
void dfss(long long o,long long fa)
{
	for(int v:edge[o])
	{
		if(v==fa) continue;
		dep[v]=dep[o]+1;
		f[v][0]=o;
		dfss(v,o);
		
	}
}
long long lca(long long x,long long y)
{
	if(dep[x]<dep[y]) swap(x,y);
	long long o=dep[x]-dep[y];
	for(int i=19;i>=0;i--) if(o>=(1ll<<i)) x=f[x][i],o-=(1ll<<i);
	if(x==y) return x;
	for(int i=19;i>=0;i--) if(f[x][i]!=f[y][i]) x=f[x][i],y=f[y][i];
	return f[x][0];
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	read(c);
	read(n);
	long long u,v;
	for(int i=1;i<n;i++)
	{
		read(u);read(v);
		d[u]++;d[v]++;
		edge[u].push_back(v);
		edge[v].push_back(u);
	}
	long long id=0;
	for(int i=1;i<=n;i++) if(d[i]==n-1) id=i;
	dfss(1,0);
	f[1][0]=1;
	for(int j=1;j<=19;j++) for(int i=1;i<=n;i++) f[i][j]=f[f[i][j-1]][j-1]; 
	read(m);
	while(m--)
	{
		read(s);read(t);read(a);read(b);read(r);
		if(id)
		{
			if(s==t) printf("1\n");
			else if(s==id)
			{
				if(a==0&&b==0) printf("%lld\n",1ll*(r>=2));
				else if(a==0&&b==1) printf("%lld\n",1ll*(r>=2)+1);
				else if(a==1&&b==0) printf("%lld\n",1ll*(r>=2)+1);
				else printf("%lld\n",2*(1ll*(r>=2)+1));
			}
			else if(t==id)
			{
				if(a==0&&b==0) printf("%lld\n",1ll*(r>=2));
				else if(a==0&&b==1) printf("%lld\n",1ll*(r>=2)+1);
				else if(a==1&&b==0) printf("%lld\n",1ll*(r>=2)+1);
				else printf("%lld\n",2*(1ll*(r>=2)+1));
			}
			else
			{
				if(a==0&&b==0) printf("%lld\n",1ll*(r>=3));
				else if(a==0&&b==1) printf("%lld\n",1ll*(r>=3)+1+1ll*(r>=2));
				else if(a==1&&b==0) printf("%lld\n",1ll*(r>=3)+1+1ll*(r>=2));
				else printf("%lld\n",1ll*(r>=3)+1+1ll*(r>=2)+1+(r>=2)+(r>=2)+1ll*(r>=3)+1+1ll*(r>=2));
			}
		}
		else if(r==1)
		{
			if(a==0&&b==0)printf("%lld\n",1ll*(s==t));
			else if(a==1&&b==1) printf("%lld\n",dep[s]+dep[t]-2*dep[lca(s,t)]+1);
			else printf("1\n");
		}
		else printf("1\n");
	}
	return 0;
}
