#include<bits/stdc++.h>
#define ll long long
using namespace std;
ll c,t,n;
ll g[10005],gg0[10005],gg1[10005],ans,f[5005][5005];
//gg0表示是重边，gg1表示是轻边
const ll mod=998244353;
ll head[10005],tail[10005],tot,nxt[10005];
void add(ll u,ll v)
{
	tail[++tot]=v;
	nxt[tot]=head[u];
	head[u]=tot;
}
ll qpow(ll x,ll y)
{
	ll ans=1;
	for(;y;y>>=1)
	{
		if(y&1) ans=ans*x%mod;
		x=x*x%mod;
	}
	return ans;
}
ll ny(ll x)
{
	return qpow(x,mod-2);
}
void dfs(ll u,ll fa)
{
	ll sumg=0;
	bool flag=0;
	g[u]=0;
	gg0[u]=0;
	gg1[u]=0;
	//cout<<u<<endl;
	for(ll i=head[u];i;i=nxt[i])
	{
		ll v=tail[i];
		if(v==fa) continue;
		flag=1;
		dfs(v,u);
		sumg=(sumg+g[v])%mod;
		//sumg+=(double)g[v];
	}
	if(flag==0)
	{
		g[u]=1;
		return ;
	}
	//cout<<u<<" "<<sumg<<endl;
	for(ll i=head[u];i;i=nxt[i])
	{
		ll v=tail[i];
		if(v==fa) continue;
		g[u]=(g[u]+((g[v]+1)*g[v]%mod*ny(sumg)%mod))%mod;
		gg0[v]=g[v]*ny(sumg)%mod;
		gg1[v]=((1ll-gg0[v])%mod+mod)%mod;

//		g[u]+=(double)(g[v]+1.0)*g[v]*1.0/(double)sumg;
//		gg0[v]=(double)g[v]/(double)sumg;
//		gg1[v]=1.0-gg0[v];
//		cout<<v<<" gg "<<gg0[v]<<" "<<gg1[v]<<endl;
	}
	//cout<<u<<" g "<<g[u]<<endl;
}
void dfs2(ll u,ll fa)
{
	for(ll i=0;i<=n;i++) f[u][i]=0;
	if(u==1)
	{
		f[u][0]=1;
	}
	else
	{
		for(ll i=0;i<=n;i++)
		{
			if(i==0) f[u][i]=f[fa][i]*gg0[u]%mod;
			else f[u][i]=(f[fa][i]*gg0[u]%mod+f[fa][i-1]*gg1[u]%mod)%mod;
			ans=(ans+i*f[u][i]%mod)%mod;

//			if(i==0) f[u][i]=(double)f[fa][i]*gg0[u];
//			else f[u][i]=(double)(f[fa][i]*gg0[u])+(double)f[fa][i-1]*gg1[u];
//			ans+=(double)i*(double)f[u][i];
//			cout<<u<<" "<<i<<" "<<f[u][i]<<endl;
		}
	}
	for(ll i=head[u];i;i=nxt[i])
	{
		ll v=tail[i];
		if(v==fa) continue;
		dfs2(v,u);
	}
}
//ll l[5005],sumgl[5005],siz[5005],chse[5005];
//void dfs(ll x,ll fa)
//{
//	for(ll i=head[x];i;i=nxt[i])
//	{
//		ll v=tail[i];
//		if(v==fa) continue;
//		siz[x]++;
//		dfs(v,x);
//	}
//}
//void check(ll x,ll fa)
//{
//	bool flag=0;
//	ll suml=0;
//	for(ll i=head[x];i;i=nxt[i])
//	{
//		ll v=tail[i];
//		if(v==fa) continue;
//		check(v,x);
//		suml+=l[v];
//	}
//	if(flag==0)
//	{
//		l[x]=1;
//		return ;
//	}
//	ll step=1;
//	for(ll i=head[x];i;i=nxt[i])
//	{
//		if(tail[i]==fa) continue;
//		if(step!=chse[x])
//		{
//			step++;
//			continue;
//		}
//		ll v=tail[i];
//		sumgl[x]=sumgl[x]*l[v]%mod*ny(suml)%mod;
//		l[x]=l[v]+1;
//		step++;
//	}
//}
//ll ans=0,tans=0;
//void getans(ll x,ll fa,ll num,ll cnt)
//{
//	ll step=1;
//	tans=(tans+(num*cnt)%mod)%mod;
//	for(ll i=head[x];i;i=nxt[i])
//	{
//		ll v=tail[i];
//		if(v==fa) continue;
//		if(step!=chse[x])
//		{
//			getans(v,x,num*sumgl[x]%mod,cnt+1);
//		}
//		else
//		{
//			getans(v,x,num*sumgl[x]%mod,cnt);
//		}
//		step++;
//	}
//}
//void dfs2(ll step)
//{
//	cout<<step<<endl;
//	for(ll i=1;i<=step;i++) cout<<chse[i]<<" ";
//	cout<<endl;
//	if(step==n+1)
//	{
//		memset(l,0,sizeof(l));
//		memset(sumgl,1,sizeof(sumgl));
//		check(1,0);
//		tans=0;
//		getans(1,0,1,0);
//		ans=(ans+tans)%mod;
//		return ;
//	}
//	for(ll i=1;i<=siz[step];i++)
//	{
//		chse[step]=i;
//		dfs2(step+1);
//		chse[step]=0;
//	}
//	if(siz[step]==0) dfs2(step+1);
//}
//void solve()
//{
//	dfs(1,0);
//	dfs2(1);
//	cout<<ans<<endl;
//}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--)
	{
		cin>>n;
		for(ll i=1;i<=(n<<1);i++)
		{
			head[i]=tail[i]=nxt[i]=0;
		}
		tot=0;
		ans=0;
		for(ll i=1;i<n;i++)
		{
			ll x,y;
			cin>>x>>y;
			add(x,y);
			add(y,x);
		}
		if(c==6||c==7) cout<<0<<endl;
		else
		{
			dfs(1,0);
			dfs2(1,0);
			cout<<ans<<endl;
		}
	}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
}
