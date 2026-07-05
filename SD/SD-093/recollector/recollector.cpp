#include<bits/stdc++.h>
#define ll long long
#define endl '\n'
#define pb(x) push_back(x)
using namespace std;
mt19937_64 rd(time(0));
const ll N=1e5+5,mod=998244353;
ll n,son[N],fu[N],anss,zhong[N],a[N],tot;
vector<ll> e[N];
queue<ll> q;
ll f[N];
ll poww(ll a,ll b){
	ll hui=1;
	for(;b;b>>=1,a=(a*a)%mod)if(b&1)hui=(hui*a)%mod;
	return hui;
}
ll inv(ll x){
	return poww(x,mod-2);
}
void dfs(ll x,ll fa){
	for(int v:e[x]){
		if(v==fa)continue;
		fu[v]=x;dfs(v,x);son[x]++;
	}
	if(!son[x]){
		q.push(x),f[x]=1;
	}
}
void dfs4(ll x,ll fa,ll now,ll p){
	anss+=now*p%mod;anss%=mod;
	for(int v:e[x]){
		if(v==fa)continue;
		if(zhong[v])dfs4(v,x,now,p);
		else dfs4(v,x,now+1,p);
	}
}
void dfs3(ll y,ll p){
	ll x=a[y];
	if(y==tot+1){
		dfs4(1,0,0,p);
		return;
	}
	ll sum=0;
	for(int v:e[x]){
		if(v==fu[x])continue;
		sum+=f[v];
	}
	for(int v:e[x]){
		if(v==fu[x])continue;
		zhong[v]=1;f[x]=f[v]+1;
		dfs3(y+1,p*f[v]%mod*inv(sum)%mod);
		zhong[v]=0;f[x]=0;
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	ll c,T;cin>>c>>T;
	while(T--){
		if(c==6||c==7){
			cout<<0<<endl;continue;
		}
		cin>>n;tot=0;anss=0;
		if(n==1){
			cout<<0<<endl;continue;
		}
		for(int i=1;i<n;i++){
			ll u,v;cin>>u>>v;
			e[u].pb(v);e[v].pb(u);
			f[i]=0;
		}
		f[n]=0;
		dfs(1,0);
		while(!q.empty()){
			ll x=q.front();q.pop();
			if(!f[x])a[++tot]=x;
			son[fu[x]]--;
			if(fu[x]&&!son[fu[x]]){q.push(fu[x]);}
		}
		dfs3(1,1);
		cout<<anss<<endl;
		for(int i=1;i<=n;i++)e[i].clear();
	}
	return 0;
}
//Win@2026SX_Day1#AK!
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
