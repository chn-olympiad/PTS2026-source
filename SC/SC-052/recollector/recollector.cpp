#include<bits/stdc++.h>
#define ll long long
#define mod 998244353 
#define pll pair<ll,ll>
#define maxn 5005
using namespace std;
ll rt[maxn][maxn];
ll invrt[maxn][maxn]; 
ll r2[maxn];
vector<ll> ed[maxn];
ll dp[maxn];
ll inv[maxn*2];
ll tmp[maxn]; 
ll len[maxn];
pll exgcd(ll a,ll b){
	if(a==0) return make_pair(0,1);
	pll get=exgcd(b%a,a);
	swap(get.first,get.second); 
	get.first-=b/a*get.second;
	return get; 
} 
ll quick_pow(ll a,ll b){
	ll ret=1;
	while(b){
		if(b&1){
			ret*=a;
			ret%=mod;
		}
		a*=a;
		a%=mod;
		b/=2;
	}
	return ret;
}
ll getinv(ll x){
	ll gtv=exgcd(x,mod).first;
	if(gtv<0){
		gtv+=(-gtv)/mod*mod;
		gtv+=2*mod;
		gtv%=mod;
	}
	gtv%=mod;
	return gtv;
}
void dodp(ll siz1,ll v,ll siz2){
	for(ll i=0;i<=siz1+siz2;i++){
		tmp[i]=0;
	}
	for(ll i=0;i<=siz1;i++){
		for(ll j=1;j<=siz2;j++){
			tmp[i+j]+=dp[i]*rt[v][j]%mod;
			tmp[i+j]%=mod;
		}
	}
	for(ll i=0;i<=siz1+siz2;i++){
		dp[i]=tmp[i];
	} 
}
void rollbackdp(ll siz1,ll v,ll siz2){
	for(ll i=0;i<=siz1;i++){
		tmp[i]=0;
	}
	for(ll i=siz1;i>=0;i--){
		tmp[i]=dp[i+siz2]*invrt[v][siz2]%mod;
		for(ll j=1;j<=siz2;j++){
			dp[i+j]-=tmp[i]*rt[v][j]%mod;
			dp[i+j]+=mod;
			dp[i+j]%=mod;
		}
	}
	for(ll i=0;i<=siz1;i++){
		dp[i]=tmp[i];
	}
}
void workson(ll v,ll fa,ll siz1,ll siz2){
	rollbackdp(siz1-siz2,v,siz2);
	for(ll i=0;i<=siz1-siz2;i++){
		for(ll j=1;j<=siz2;j++){
			r2[v]+=dp[i]*rt[v][j]%mod*i%mod*inv[i+j]%mod;
			r2[v]%=mod;
			rt[fa][j+1]+=dp[i]*rt[v][j]%mod*j%mod*inv[i+j]%mod;
			rt[fa][j+1]%=mod;
		}
	}
	dodp(siz1-siz2,v,siz2);
} 
void dfs(ll cur,ll fa){
	
	ll sum=0;
	ll mx=0;
	vector<ll> son;
	for(ll i=0;i<ed[cur].size();i++){
		if(ed[cur][i]==fa) continue;
		son.push_back(ed[cur][i]);
		dfs(ed[cur][i],cur);
		
		sum+=len[ed[cur][i]];
		mx=max(mx,len[ed[cur][i]]);
	}memset(dp,0,sizeof(dp));
	ll sm2=0;
	dp[0]=1;
	if(son.size()==1){
		len[cur]=mx+1;
		for(ll i=1;i<=len[cur];i++){
			rt[cur][i]=rt[son[0]][i-1];
			invrt[cur][i]=invrt[son[0]][i-1];
		}
		r2[son[0]]=0;
		return;
	}
	for(ll i=0;i<son.size();i++){
		dodp(sm2,son[i],len[son[i]]);
		sm2+=len[son[i]];
	}
	for(ll i=0;i<son.size();i++){
		workson(son[i],cur,sum,len[son[i]]);
	}
	if(!son.size()){
		rt[cur][1]=1;
	}
	for(ll i=1;i<=mx+1;i++){
		invrt[cur][i]=getinv(rt[cur][i]);
	}
	len[cur]=mx+1;
}
ll ans=0;
void dfs2(ll cur,ll fa,ll d){
	d+=r2[cur];
	d%=mod;
	ans+=d;
	ans%=mod;
	for(ll i=0;i<ed[cur].size();i++){
		if(ed[cur][i]==fa) continue;
		dfs2(ed[cur][i],cur,d);
	}
}
ll n;
void init(){
	cin>>n;
	for(ll i=1;i<n;i++){
		ll u,v;
		cin>>u>>v;
		ed[u].push_back(v);
		ed[v].push_back(u);
	}
	for(ll i=1;i<=10000;i++){
		inv[i]=getinv(i);
	}
}
void clear(){
	for(ll i=0;i<=n;i++){
		ed[i].clear();
		
		for(ll j=0;j<=len[i];j++){
			rt[i][j]=0;
			invrt[i][j]=0;
		}len[i]=0;
		r2[i]=0;
	}
}
bool f2;
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	ll c;
	cin>>c;
	ll t;
	cin>>t;
	while(t--){
		init();
		dfs(1,-1);
		dfs2(1,-1,0);
		cout<<ans<<"\n";
		ans=0;
		clear();
	}
	return 0;
}