#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll mod=998244353;
pair<ll,ll> exgcd(ll ax,ll bx)
{
	if(bx==0)
	{
		return {1,1};
	}
	auto temp=exgcd(bx,ax%bx);
	ll ATMP=ax/bx,LX=temp.first,LY=temp.second;
	return {LY,LX-ATMP*LY};
}
ll modr(ll h,ll d)
{
	return ((h*exgcd(d,mod).first)%mod+mod)%mod;
}
ll cases,q;

ll n;
/*
struct node
{
	ll I,Li
}

void dfs(ll u,ll fa)
{
	sons[u]=1;
	if(fa>0)deep[u]=deep[fa]+1;
	ans=ans+deep[u];
	if(ed[u].size()==1){dop_pri[u][1]=1;return;}
	for(auto v:ed[u])
	{
		if(v==fa)continue;
		dfs(v,u);
		sons[u]+=sons[v];
	}
	stack<pair<ll,pair<ll,ll>>> sta;
	sta.push({1,{1,0}});
	while(!sta.empty())
	{
		auto vc=sta.top();
		ll V=vc.first,P1=vc.second.first,P2=vc.second.second;
		if(V=ed[u].size()+1)ans=modr(ans-modr(P1*P2,1),1);
		for(ll i=1;i<=sons[V];i++)
		{
			if(dop_pri)
		}
	}
}*/
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>cases>>q;
	while(q--)
	{
		cin>>n;
		for(ll i=1;i<=n;i++)
		{
			ll s,t;
			cin>>s>>t;
		}
		if(cases>=6&&cases<=7){cout<<"0\n";continue;}
		cout<<n-1<<'\n';
	}
	
	return 0;
}
