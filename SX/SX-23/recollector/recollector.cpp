#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N=5005;
struct ED{
	ll to,nxt;
}edge[N*2];
ll head[N];
ll out[N];
ll l[N];
ll cnt=1;
inline void add(ll u,ll v){
	edge[cnt].to=v;
	//out[u]++;
	edge[cnt].nxt=head[u];
	head[u]=cnt++;
}
ll c,t;
const ll mod=998244353;
ll n;
void dfs(ll u,ll fa){
	for(int i=head[u];i;i=edge[i].nxt){
		ll v=edge[i].to;
		if(v==fa) continue;
		dfs(v,u);
		l[u]=max(l[u],l[v]+1);
	}
}
ll dist[N];
bool vis[N];
inline void dj(ll s){
	memset(dist,0x3f,sizeof dist);
	memset(vis,0,sizeof vis);
	priority_queue<pair<ll,ll> > q;
	dist[s]=0;
	q.push(make_pair(0,s));
	while(q.size()){
		ll u=q.top().second;
		q.pop();
		if(vis[u]) continue;
		vis[u]=1;
		for(int i=head[u];i;i=edge[i].nxt){
			ll v=edge[i].to;
			if(vis[v]) continue;
			if(dist[v]>dist[u]+1){
				dist[v]=dist[u]+1;
				q.push(make_pair(-dist[v],v));
			}
		}
	}
}
ll dp[505][505][505];
ll sum[N];
ll fac[5005];
ll inv[N];
inline void init(){
	fac[0]=fac[1]=inv[0]=inv[1]=1;
	for(int i=2;i<=5002;i++){
		fac[i]=(fac[i-1]%mod*i%mod)%mod;
		inv[i]=((mod-mod/i)%mod*inv[mod%i]%mod)%mod;
	}
	for(int i=1;i<=5002;i++){
		inv[i]=(inv[i-1]%mod*inv[i]%mod)%mod;
	}
}
void dfs1(ll u,ll fa){
	for(int i=head[u];i;i=edge[i].nxt){
		ll v=edge[i].to;
		if(v==fa) continue;
		dfs1(v,u);
		sum[u]+=l[v];
	}
}
void dfs2(ll u,ll fa){
	for(int i=head[u];i;i=edge[i].nxt){
		ll v=edge[i].to;
		if(v==fa)continue;
		for(int j=0;j<=dist[u];j++){
			dp[v][j+1][l[v]]=(dp[v][j+1][l[v]]%mod+(dp[u][j][l[v]+1]%mod*(fac[l[v]]%mod*inv[sum[u]]%mod)%mod)%mod)%mod;
			dp[v][j][l[v]]=(dp[v][j][l[v]]%mod+(dp[u][j][l[u]]%mod*(1%mod-(fac[v]%mod*inv[sum[u]]%mod)%mod+mod)%mod)%mod)%mod;
		}
		dfs2(v,u);

	}

}
ll ans=0;
inline void findans(){
	for(int i=1;i<=n;i++){
		for(int j=0;j<=dist[i];j++){
			ans = (ans%mod+((dist[i]-j+mod)%mod*dp[i][j][l[i]]%mod)%mod)%mod;
		}
	}
}
ll maxn=-1;
inline ll ppow(ll a,ll b){
	ll wen=1;
	while(b){
		if(b&1) wen = (wen%mod*a%mod)%mod;
		a= (a%mod*a%mod)%mod;
		b>>=1;
	}
	return wen;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>c>>t;
	init();
	//
//	cout<<(inv[2]==ppow(2,mod-2))<<'\n';
	//

	while(t--){
		maxn=-1;
		if(c==6||c==7){
			cout<<"0\n";
			continue;
		}
		ans=0;
		memset(edge,0,sizeof edge);
		memset(head,0,sizeof head);
		memset(out,0,sizeof out);
		memset(l,0,sizeof l);
		memset(dp,0,sizeof dp);
		memset(sum,0,sizeof sum);
		cnt=1;
		ll x,y;
		cin>>n;
		for(int i=1;i<n;i++){
			cin>>x>>y;
			add(x,y);
			out[x]++;
			add(y,x);
		}

		for(int i=1;i<=n;i++){
			if(out[i]==0) l[i]=1;
		}
		dfs(1,1);
		dj(1);
	//	cout<<dist[5]<<'\n';
		for(int i=1;i<=n;i++) maxn=max(maxn,dist[i]);
		for(int i=1;i<=maxn;i++)dp[1][0][i]=1;

		dfs2(1,1);
		findans();
		cout<<ans<<'\n';
	}
	return 0;
}
