#include<bits/stdc++.h>
#define int long long
using namespace std;
const int M=5010,N=10010,mod=998244353;
int c,t,n,x,y,fl,g[M][M],f[M][M],fr[M][M],tp[M],tpr[M],s,mx[M],sz[M],nxt[N],h[M],to[N],tot,d[M];vector<int> v;
void add(int x,int y)
{
	nxt[++tot]=h[x];
	to[tot]=y,h[x]=tot;
	nxt[++tot]=h[y];
	to[tot]=x,h[y]=tot,++d[x],++d[y];
}
int qp(int a,int b)
{
	int s=1;
	while(b)
	{
		if(b&1)s=s*a%mod;
		a=a*a%mod,b>>=1;
	}
	return s;
}
void dfs(int x,int l)
{
	sz[x]=1;
	if(d[x]==1&&l)
	{
		g[x][1]=1,mx[x]=1;
		return;
	}
	for(int ii=h[x];ii;ii=nxt[ii])
	{
		int y=to[ii];
		if(y==l)continue;
		dfs(y,x);
		mx[x]=max(mx[x],mx[y]+1),sz[x]+=sz[y];
	}
	for(int i=1;i<=mx[x];++i)g[x][i]=0;
	int cnt=0;
	f[0][0]=1,tp[0]=0,v.clear();
	for(int ii=h[x];ii;ii=nxt[ii])
	{
		int y=to[ii];
		if(y==l)continue;
		++cnt,v.push_back(y);
		tp[cnt]=tp[cnt-1]+mx[y];
//		for(int i=0;i<=tp[cnt];++i)f[cnt][i]=0;
		for(int i=1;i<=mx[y];++i)
			for(int j=tp[cnt-1];j>=0;--j)
				f[cnt][i+j]=(f[cnt][i+j]+f[cnt-1][j]*g[y][i])%mod;
	}
	int rcnt=cnt+1,siz=v.size();
	fr[rcnt][0]=1,tpr[rcnt]=0;
	for(int id=siz-1,y;id>=0;--id)
	{
		y=v[id];
		if(y==l)continue;
		--rcnt;
		tpr[rcnt]=tpr[rcnt+1]+mx[y];
//		for(int i=0;i<=tpr[rcnt];++i)fr[rcnt][i]=0;
		for(int i=1;i<=mx[y];++i)
			for(int j=tpr[rcnt+1];j>=0;--j)
				fr[rcnt][i+j]=(fr[rcnt][i+j]+fr[rcnt+1][j]*g[y][i])%mod;
	}
	int lc=-1,rc=1;
	for(int ii=h[x];ii;ii=nxt[ii])
	{
		int y=to[ii];
		if(y==l)continue;
		++lc,++rc;
		for(int i=1;i<=mx[y];++i)
		{
			if(!g[y][i])continue;
			for(int j=tp[lc]+tpr[rc],t;j>=0;--j)
			{
				t=0;
				for(int k=0;k<=j;++k)t=(t+f[lc][k]*fr[rc][j-k])%mod;
				s=(s+t*j%mod*qp(j+i,mod-2)%mod*sz[y]%mod*g[y][i])%mod,g[x][i+1]=(g[x][i+1]+t*g[y][i]%mod*i%mod*qp(j+i,mod-2))%mod;
			}
		}
	}
	for(int i=cnt+1;i>=0;--i)
	{
		for(int j=0;j<=tp[i];++j)f[i][j]=0;
		tp[i]=0;
		for(int j=0;j<=tpr[i];++j)fr[i][j]=0;
		tpr[i]=0;
	}
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	std::ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
	cin>>c>>t;
	while(t--)
	{
		cin>>n,fl=1,s=0,tot=0;
		for(int i=1;i<=n;++i)mx[i]=h[i]=d[i]=0;
		for(int i=1;i<n;++i)
		{
			cin>>x>>y;
			if(x!=i||y!=i+1)fl=0;
			add(x,y);
		}
		if(fl)
		{
			cout<<"0\n";
			continue;
		}
		dfs(1,0);
		cout<<s<<'\n';
	}
	return 0;
}
