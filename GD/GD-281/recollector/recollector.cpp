#include<bits/stdc++.h>
using namespace std;
const long long mod=998244353;
long long C,T,n,s[5005],fjc[10005],h[5005],aa[5005],gs,gg[5005],g1[2][5005],g2[5005][5005],a[5005][5005],c[5005],f[5005],an;
struct bian{long long n,d;}b[10005];
long long ksm(long long x,long long y)
{
	long long xx=1;
	while(y)
	{
		if(y&1)xx=xx*x%mod;
		x=x*x%mod;
		y>>=1;
	}
	return xx;
}
void hi(long long x,long long y)
{
	s[x]=1;
	for(int i=h[x];i;i=b[i].n)
	{
		if(b[i].d==y)continue;
		hi(b[i].d,x);
		s[x]+=s[b[i].d];
	}
	gs=0;
	for(int i=h[x];i;i=b[i].n)if(b[i].d!=y)aa[++gs]=b[i].d;
	for(int i=0;i<=n;i++)a[x][i]=g1[0][i]=g2[gs+1][i]=0;
	if(!gs)
	{
		a[x][1]=1;
		return ;
	}
	g1[0][0]=1;
	g2[gs+1][0]=1;
	long long sx=1;
	for(int i=gs;i>=1;i--)
	{
		sx+=s[aa[i]];
		for(int j=0;j<=s[x];j++)g2[i][j]=0;
		for(int j=1;j<=sx;j++)
		{
			if(!a[aa[i]][j])continue;
			for(int k=sx;k>=j;k--)
			{
				if(!g2[i+1][k-j])continue;
				(g2[i][k]+=g2[i+1][k-j]*a[aa[i]][j])%=mod;
			}
		}
	}
	sx=1;
	for(int i=h[x],w=1;i;i=b[i].n)
	{
		if(b[i].d==y)continue;
		sx+=s[b[i].d];
		for(int j=0;j<=s[x];j++)g1[w&1][j]=gg[j]=0;
		for(int j=0;j<=s[x]-sx;j++)
		{
			if(!g2[w+1][j])continue;
			for(int k=s[x]-s[b[i].d];k>=j;k--)
			{
				if(!g1[w&1^1][k-j])continue;
				(gg[k]+=g1[w&1^1][k-j]*g2[w+1][j])%=mod;
			}
		}
		for(int j=1;j<sx;j++)
		{
			if(!a[b[i].d][j])continue;
			for(int k=0;k<=s[x]-s[b[i].d];k++)
			{
				if(!gg[k])continue;
				(c[b[i].d]+=a[b[i].d][j]*gg[k]%mod*j%mod*fjc[j+k])%=mod;
				(a[x][j+1]+=a[b[i].d][j]*gg[k]%mod*j%mod*fjc[j+k])%=mod;
			}
		}
		for(int j=1;j<=sx;j++)
		{
			if(!a[b[i].d][j])continue;
			for(int k=sx;k>=j;k--)
			{
				if(!g1[w&1^1][k-j])continue;
				(g1[w&1][k]+=g1[w&1^1][k-j]*a[b[i].d][j])%=mod;
			}
		}
		w++;
	}
}
void hello(long long x,long long y)
{
	if(x>1)f[x]=(f[y]+mod+1-c[x])%mod;
	for(int i=h[x];i;i=b[i].n)
	{
		if(b[i].d==y)continue;
		hello(b[i].d,x);
	}
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	fjc[0]=1;
	for(int i=1;i<=10000;i++)fjc[i]=ksm(i,mod-2);
	cin>>C>>T;
	while(T--)
	{
		cin>>n;
		an=0;
		for(int i=1;i<=n;i++)
		{
			h[i]=c[i]=0;
			for(int j=0;j<=n;j++)a[i][j]=0;
		}
		for(int i=1,x,y;i<n;i++)
		{
			cin>>x>>y;
			b[i]={h[x],y},h[x]=i;
			b[i+n]={h[y],x},h[y]=i+n;
		}
		hi(1,1);
		hello(1,1);
		for(int i=1;i<=n;i++)
		{
			(an+=f[i])%=mod;
		}
		cout<<an<<'\n';
	}
	return 0;
}
