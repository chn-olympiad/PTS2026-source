#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int MOD=998244353;
ll mol(ll x)
{
	return x>=MOD?x-MOD:x;
}
ll qpow(ll a,ll b)
{
	if(a==0)return 0;
	ll res=1;
	while(b)
	{
		if(b&1)res=res*a%MOD;
		a=a*a%MOD;b>>=1;
	}
	return res;
}
ll inv[5005];
//求出每条边作为轻边的概率，求和
//本质树上背包记录方案数 
//各个子树独立 
ll c,t;
ll n;
struct ed
{
	ll v,next;
}edge[10005];
ll head[5005],cnt;
void add(ll u,ll v)
{
	edge[++cnt].v=v;edge[cnt].next=head[u];head[u]=cnt;
	edge[++cnt].v=u;edge[cnt].next=head[v];head[v]=cnt;
}
ll dp[5005][5005],ls[5005],sz[5005],in[5005],nd[5005],res[5005];
void dfs(ll id,ll fa)
{
	bool ok=0;
	sz[id]=0;
	dp[id][0]=1;
	for(ll i=head[id];i;i=edge[i].next)
	{
		ll v=edge[i].v;
		if(v==fa)continue;
		ok=1;
		dfs(v,id);
		for(ll j=0;j<=sz[id];++j)ls[j]=dp[id][j],dp[id][j]=0;
		for(ll j=0;j<=sz[id];++j)
			for(ll k=1;k<=sz[v];++k)
			dp[id][j+k]=mol(dp[id][j+k]+ls[j]*dp[v][k]%MOD);
		sz[id]+=sz[v];
	}
	if(!ok)
	{
		dp[id][1]=1;sz[id]=1;return;
	}
	memset(nd,0,sizeof(nd));
	for(ll i=head[id];i;i=edge[i].next)
	{
		ll v=edge[i].v;
		if(v==fa)continue;
		for(ll j=0;j<=sz[v];++j)in[j]=qpow(dp[v][j],MOD-2);
		memcpy(ls,dp[id],sizeof(ls));
		for(ll j=0;j<=sz[id]-sz[v];++j)
		{
			ll val=0;
			for(ll k=1;k<=sz[v];++k)
				if(dp[v][k])
				{
					val=ls[j+k]*in[k]%MOD;break;
				}
			if(!val)continue; 
			for(ll k=1;k<=sz[v];++k)
			ls[j+k]=mol(ls[j+k]-val*dp[v][k]%MOD+MOD),nd[k+1]=mol(nd[k+1]+dp[v][k]*val%MOD*inv[j+k]%MOD*k%MOD),res[v]=mol(res[v]+dp[v][k]*val%MOD*inv[j+k]%MOD*j%MOD);
		}
	}
	memcpy(dp[id],nd,sizeof(dp[id]));
	++sz[id];
	for(ll j=sz[id];j;--j)
		if(dp[id][j])
		{
			sz[id]=j;break;
		}
}//分组背包，你需要退掉一组 
//或者说卷积， 
ll h;
void dfs2(ll id,ll fa)
{
	res[id]=mol(res[id]+res[fa]);
	h=mol(h+res[id]);
	for(ll i=head[id];i;i=edge[i].next)
	{
		ll v=edge[i].v;
		if(v==fa)continue;
		dfs2(v,id);
	}
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(ll i=1;i<=5000;++i)inv[i]=qpow(i,MOD-2);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>c>>t;
	while(t--)
	{
		memset(head,0,sizeof(head));cnt=0;memset(dp,0,sizeof(dp));memset(res,0,sizeof(res));h=0;
		cin>>n;
		ll u,v;
		for(ll i=1;i<n;++i)cin>>u>>v,add(u,v);
		dfs(1,0);
		dfs2(1,0);
		cout<<h<<'\n';
	}
}
//祂自会归来 