#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll mod=998244353,N=5002;
ll n,l[N][N],c,T,siz[N],tmp[N],pre[N][N],suf[N][N];
ll ans,lst2[N],nxt2[N],sum1[N],sum2[N],inv[N];
vector<int> G[N];
ll qpow(ll x,ll y){
	if(!y)return 1;
	ll k=qpow(x,y>>1);
	if(y&1)return k*k%mod*x%mod;
	return k*k%mod;
}
void init(){
	for(int i=1;i<=5000;i++){
		inv[i]=qpow(i,mod-2);
	}
}
void dfs(int u,int fa){
	siz[u]=1;
	ll lst=0;
	pre[0][0]=1;
	for(auto v:G[u]){
		if(v==fa)continue;
		dfs(v,u);
		for(int i=0;i<=sum1[lst];i++){
			for(int j=1;j<=siz[v];j++){
				(pre[v][i+j]+=pre[lst][i]*l[v][j]%mod)%=mod;
			}
		}
		siz[u]+=siz[v];
		lst2[v]=lst;
		sum1[v]=sum1[lst]+siz[v];
		lst=v;
	}
	if(!lst){
		l[u][1]=1;
		return;
	}
	lst=0;
	suf[0][0]=1;
	for(int i=G[u].size()-1;i>=0;i--){
		int v=G[u][i];
		if(v==fa)continue;
		for(int i=0;i<=sum2[lst];i++){
			for(int j=1;j<=siz[v];j++){
				(suf[v][i+j]+=suf[lst][i]*l[v][j]%mod)%=mod;
			}
		}
		nxt2[v]=lst;
		sum2[v]=sum2[lst]+siz[v];
		lst=v;
	}
//	cout <<suf[5][3]<<"\n";
	for(auto v:G[u]){
		if(v==fa)continue;
		for(int i=0;i<=siz[u];i++)tmp[i]=0;
		for(int i=0;i<=sum1[lst2[v]];i++){
//			cout <<pre[lst2[v]][i]<<" "<<sum2[nxt2[v]]<<" ";
			for(int j=0;j<=sum2[nxt2[v]];j++){
//				cout <<suf[nxt2[v]][j]<<" ";
				(tmp[i+j]+=pre[lst2[v]][i]*suf[nxt2[v]][j]%mod)%=mod;
			}
//			cout <<"\n";
		}
//		cout <<"\n";
//		cout <<-1<<" ";
//		for(int i=0;i<=siz[u];i++)cout <<tmp[i]<<" ";
//		cout <<"\n";
		ll sum4=0;
		for(int i=1;i<=siz[v];i++){
			ll sum3=0;
			for(int j=0;j<=sum1[lst2[v]]+sum2[nxt2[v]];j++){
				(sum3+=l[v][i]*tmp[j]%mod*(i*inv[i+j]%mod)%mod)%=mod;
			}
//			cout <<u<<" "<<v<<" "<<i<<" "<<sum3<<"\n";
//			ll x=((1-sum3+mod)%mod);
//			cout <<v<<" "<<i<<" "<<siz[v]<<" "<<inv[3]<<" "<<((1-sum3+mod)%mod)<<"\n";
//			cout <<-1<<" "<<inv[3]*siz[v]%mod<<" "<<x*siz[v]%mod<<"\n";
			(l[u][i+1]+=sum3)%=mod;
			(sum4+=sum3)%=mod;
//			(ans+=x*siz[v]%mod)%=mod;
		}
		(ans+=(1-sum4+mod)%mod*siz[v]%mod)%=mod;
	}
//	cout <<u<<"\n";
//	for(int i=1;i<=siz[u];i++)cout <<l[u][i]<<" ";
//	cout <<"\n";
}
void solve(){
	cin >>n;
	for(int i=1;i<=n;i++)G[i].clear();
	ans=0;
	for(int i=1;i<=n;i++){
		for(int j=0;j<=n;j++){
			pre[i][j]=suf[i][j]=l[i][j]=0;
		}
		sum1[i]=sum2[i]=0;
	}
	for(int i=1;i<n;i++){
		int u,v;
		cin >>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	dfs(1,0);
	cout <<ans<<"\n";
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	init();
	cin >>c>>T;
	while(T--){
		solve();
	}
}
