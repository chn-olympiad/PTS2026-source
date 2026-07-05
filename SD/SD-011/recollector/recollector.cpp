#include<bits/stdc++.h>
#define ll long long
const ll N=5010;
const ll mod=998244353;
using namespace std;
ll qpow(ll a,ll b){
	ll res=1;
	while(b){
		if(b&1)res=res*a%mod;
		b>>=1;
		a=a*a%mod;
	}
	return res;
}
ll C,T,n;
vector<ll>G[N];
ll inv[N+10],fac[N+10],inv_fac[N+10];
void init(){
	fac[0]=1;
	for(ll i=1;i<=N;i++)fac[i]=fac[i-1]*i%mod;
	inv_fac[N]=qpow(fac[N],mod-2);
	for(ll i=N-1;i>=0;i--)inv_fac[i]=inv_fac[i+1]*(i+1)%mod;
	for(ll i=1;i<=N;i++)inv[i]=inv_fac[i]*fac[i-1]%mod;
}
ll in[N],fa[N],dfn[N],son[N];
queue<ll>Q;
ll len[N],f[N][N],ans[N];
void INIT(){
	for(ll i=1;i<=n;i++){
		G[i].clear();
		ans[i]=0;
	}
}
void dfs1(ll x,ll last){
	fa[x]=last;
	son[x]=0;
	for(ll i=0;i<G[x].size();i++){
		ll v=G[x][i];
		if(v==last)continue;
		in[x]++;
		son[x]++;
		dfs1(v,x);
	}
}
void tuopu(){
	for(ll i=1;i<=n;i++){
		if(!in[i])Q.push(i);
	}
	ll cnt=0;
	while(!Q.empty()){
		ll x=Q.front();Q.pop();
		dfn[++cnt]=x;
		in[fa[x]]--;
		if(in[fa[x]]==0){
			Q.push(fa[x]);
		}
	}
}
void tong(ll x,ll P,ll sum){
	ans[x]=(ans[x]+sum*P)%mod;
	for(ll i=0;i<G[x].size();i++){
		ll v=G[x][i];
		if(v==fa[x])continue;
		if(f[x][v])tong(v,P,sum);
		else tong(v,P,sum+1);
	}
}
void dfs2(ll cnt,ll P){
	if(cnt==n+1){
		tong(1,P,0);
		return;
	}
	ll x=dfn[cnt];
	if(!son[x]){
		len[x]=1;
		dfs2(cnt+1,P);
		return;
	}
	ll sum=0;
	for(ll i=0;i<G[x].size();i++){
		ll v=G[x][i];
		if(v==fa[x])continue;
		sum+=len[v];
	}
	for(ll i=0;i<G[x].size();i++){
		ll v=G[x][i];
		if(v==fa[x])continue;
		f[x][v]=1;
		len[x]=len[v]+1;
		dfs2(cnt+1,P*len[v]%mod*inv[sum]%mod);
		f[x][v]=0;
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	init();
	scanf("%lld%lld",&C,&T);
	while(T--){
		INIT();
		scanf("%lld",&n);
		ll flag=0;
		for(ll i=1;i<n;i++){
			ll a,b;
			scanf("%lld%lld",&a,&b);
			if(a!=i||b!=i+1)flag=1;
			G[a].push_back(b);
			G[b].push_back(a);
		}
		if(!flag){
			printf("0\n");
			continue;
		}
		dfs1(1,0);
		tuopu();
		dfs2(1,1);
		ll ANS=0;
		for(ll i=1;i<=n;i++)ANS=(ANS+ans[i])%mod;
		printf("%lld\n",ANS);
	}
	return 0;
}
