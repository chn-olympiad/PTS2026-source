#include<bits/stdc++.h>
using namespace std;
const long long mod=998244353;
int n,deep[5005],m=0,siz[5005];
long long s,s1,pre[5005][5005],b[5005],las[5005][5005],f[5005][5005],d[5005],inv1[5005];
vector<int> a1[5005],a[5005];
long long poww(long long x,long long y)
{
	long long h=1;
	while(y)
	{
		if(y&1)h=(h*x)%mod;
		x=(x*x)%mod,y>>=1;
	}
	return h;
}
void dfs2(int x,int y)
{
	siz[x]=1;
	for(int i=0;i<a1[x].size();i++)
	{
		if(a1[x][i]==y)continue;
		dfs2(a1[x][i],x),a[x].push_back(a1[x][i]),siz[x]+=siz[a1[x][i]];
	}
	return;
}
void dfs1(int x,int y)
{
	if(a[x].size()==0)
	{
		f[x][1]=deep[x]=1;
		return;
	}
	for(int i=0;i<a[x].size();i++)
		dfs1(a[x][i],x),deep[x]=max(deep[a[x][i]]+1,deep[x]);
	b[a[x].size()]=0,las[a[x].size()][0]=1;
	for(int i=a[x].size()-1;i>=0;i--)
	{
		for(int j=0;j<=b[i+1];j++)
			for(int u=1;u<=deep[a[x][i]];u++)
				las[i][j+u]=(las[i][j+u]+las[i+1][j]*f[a[x][i]][u])%mod;
		b[i]=b[i+1]+deep[a[x][i]];
	}
	m=0,pre[0][0]=1;
	for(int i=0;i<a[x].size();i++)
	{
		for(int j=0;j<=m+b[i+1];j++)d[j]=0;
		for(int j=0;j<=m;j++)
			for(int u=0;u<=b[i+1];u++)d[u+j]=(d[u+j]+pre[i][j]*las[i+1][u])%mod;
//		for(int j=0;j<=m+b[i+1];j++)cout<<d[j]<<' ';
//		cout<<'\n';
		s1=0;
		for(int j=0;j<=m+b[i+1];j++)
			for(int u=1;u<=deep[a[x][i]];u++)
				s1=(s1+(inv1[j+u]*u%mod)*(d[j]*f[a[x][i]][u]%mod))%mod,f[x][u+1]=(f[x][u+1]+(inv1[j+u]*u%mod)*(d[j]*f[a[x][i]][u]%mod))%mod; 
		s=((mod+1-s1)*siz[a[x][i]]+s)%mod;
//		cout<<a[x][i]<<':'<<s1<<'\n';
		for(int j=0;j<=m;j++)
			for(int u=1;u<=deep[a[x][i]];u++)
				pre[i+1][j+u]=(pre[i+1][j+u]+pre[i][j]*f[a[x][i]][u])%mod;
		m+=deep[a[x][i]];
	}
//	cout<<x<<'\n';
//	for(int i=0;i<=a[x].size();i++)
//	{
//		for(int j=0;j<=m;j++)cout<<pre[i][j]<<' ';
//		cout<<'\n';
//	}
	las[a[x].size()][0]=pre[0][0]=0;
	for(int i=a[x].size()-1;i>=0;i--)
	{
		for(int j=0;j<=m;j++)pre[i+1][j]=0;
		for(int j=0;j<=b[i];j++)las[i][j]=0;
		m-=deep[a[x][i]];
	}
//	cout<<x<<':';
//	for(int i=1;i<=deep[x];i++)cout<<f[x][i]<<' ';
//	cout<<'\n';
	return;
}
void poi()
{
	int x,y;
	scanf("%d",&n),s=0;
	memset(deep,0,sizeof(deep));
	for(int i=1;i<=n;i++)a[i].clear(),a1[i].clear();
	for(int i=1;i<n;i++)
	{
		scanf("%d%d",&x,&y);
		a1[x].push_back(y),a1[y].push_back(x);
	}
	dfs2(1,0),dfs1(1,0);
	printf("%lld\n",s);
	for(int i=1;i<=n;i++)
		for(int j=0;j<=deep[i];j++)f[i][j]=0;
	return;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int qw,qwe;
	scanf("%d%d",&qw,&qwe),inv1[0]=1;
	for(int i=1;i<=5000;i++)inv1[i]=poww(i,mod-2);
	for(int i=1;i<=qwe;i++)poi();








  return 0;
}
