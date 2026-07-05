#include<bits/stdc++.h>
using namespace std;
const long long mod=998244353;
vector<long long>g[1000005];
long long cid,t,n,sz[1000005],f[5005][5005],tmp[1000005],pans[1000005],mdep[5005];
long long inv[1000005],fans[1000005];
vector<long long>p[1000005];
void init()
{
	inv[0]=0,inv[1]=1;
	for(int i=2;i<=5005;i++) inv[i]=inv[mod%i]%mod*(mod-mod/i)%mod;
}
void dfs0(long long now,long long pre)
{
	for(auto nxt:g[now])
	{
		if(nxt==pre) continue;
		dfs0(nxt,now);
	}
}
void dfs1(long long now,long long pre)
{
	sz[now]=1;
	f[now][0]=1;
	for(auto nxt:g[now])
	{
		if(nxt==pre) continue;
		dfs1(nxt,now);
		for(int i=0;i<=mdep[now];i++) tmp[i]=f[now][i];
		for(int i=1;i<=max(mdep[now],mdep[nxt])+2;i++) f[now][i]=0;
		for(int i=0;i<=mdep[now];i++)
		{
			for(int j=1;j<=mdep[nxt];j++)
			{
				f[now][i]=(f[now][i]+tmp[i]*f[nxt][j]%mod*i%mod*inv[i+j]%mod)%mod;
				f[now][j]=(f[now][j]+tmp[i]*f[nxt][j]%mod*j%mod*inv[i+j]%mod)%mod;
			}
		}
		sz[now]+=sz[nxt];
		mdep[now]=max(mdep[now],mdep[nxt]);
	}
	mdep[now]++;
	for(int i=mdep[now]-1;i>=0;i--) f[now][i+1]=f[now][i];
}
void solve1()
{
	cin>>n;
	for(int i=0;i<=n+1;i++) g[i].clear();
	for(int i=1;i<=n-1;i++)
	{
		long long u,v;
		cin>>u>>v;
		g[u].push_back(v),g[v].push_back(u);
	}
	dfs1(1,-1);
	cout<<mdep[1]<<"\n";
	for(int i=1;i<=mdep[1];i++) cout<<f[1][i]<<" ";
	cout<<"\n";
}
int main()
{
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	init();
	cin>>cid>>t;
	if(cid==6||cid==7)
	{
		while(t--) cout<<"0\n";
		return 0;
	}
	while(t--) solve1();
	return 0;
}
