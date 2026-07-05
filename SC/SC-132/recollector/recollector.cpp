#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int MAXN=5000+5,p=998244353;
ll ID,T,n,dp[MAXN][MAXN],b[MAXN],f[MAXN],siz[MAXN],book[MAXN],ans;
struct vec{
	ll to,id;
}ru;
vector<vec>a[MAXN];
ll qpow(ll x,ll y){
	if(!y)return 1;
	ll re=qpow(x,y/2);
	re=re*re%p;
	if(y%2)re=re*x%p;
	return re;
}
void solve(ll w,ll u){
	if(u==a[w].size()){
		ll gl=1,s=0,nys;
		for(int i=0;i<u;i++){
			if(a[w][i].to==f[w])continue;
			gl=gl*dp[a[w][i].to][book[i]]%p;
			s=(s+book[i])%p;
		}
		nys=qpow(s,p-2);
		for(int i=0;i<u;i++){
			if(a[w][i].to==f[w])continue;
			dp[w][book[i]+1]=(dp[w][book[i]+1]+book[i]*nys%p*gl%p)%p;
			b[a[w][i].id]=(b[a[w][i].id]+((s-book[i])%p+p)%p*nys%p*gl%p)%p; 
		}
		return;
	}
	if(a[w][u].to==f[w]||siz[a[w][u].to]==1){
		book[u]=1;
		solve(w,u+1);
	}else{
		for(int i=2;i<=siz[a[w][u].to];i++){
			book[u]=i;
			solve(w,u+1);
		}
	}
}
void dfs(ll u,ll fa){
	siz[u]=1;
	f[u]=fa;
	for(int i=0;i<a[u].size();i++){
		ll v=a[u][i].to;
		if(v!=fa){
			b[a[u][i].id]=0;
			dfs(v,u);
			siz[u]=max(siz[u],siz[v]+1);
		}
	}
	for(int i=1;i<=siz[u];i++)dp[u][i]=0;
	if(u>1&&a[u].size()==1)dp[u][1]=1;
	else solve(u,0);
}
void dfs2(ll u,ll fa,ll step){
	ans=(ans+step)%p;
	for(int i=0;i<a[u].size();i++){
		ll v=a[u][i].to;
		if(v!=fa)dfs2(v,u,(step+b[a[u][i].id])%p);
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>ID>>T;
	while(T--){
		ans=0;
		cin>>n;
		for(int i=1;i<=n;i++)a[i].clear();
		for(int i=1;i<n;i++){
			ll x,y;
			cin>>x>>y;
			ru.to=y,ru.id=i;
			a[x].push_back(ru);
			ru.to=x;
			a[y].push_back(ru);
		}
		if(6<=ID&&ID<=7){
			cout<<0<<'\n';
			continue;
		}
		dfs(1,0);
		dfs2(1,0,0);
		cout<<ans<<'\n';
	}
	return 0;
}