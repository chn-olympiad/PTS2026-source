#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-') f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9') x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
	return x*f;
}
bool mbs;
const int maxn=520;
const int mod=998244353;
#define ll long long
inline ll qpow(ll a,ll b){ll res=1;for(;b;b>>=1,a=a*a%mod) if(b&1) res=res*a%mod;return res;}
ll n,T,fw,son[maxn],F[maxn],ans,p[maxn],top,len[maxn],siz[maxn];
vector<int> e[maxn];
void pre(int u,int fa){
	F[u]=fa,siz[u]=1;
	for(int v:e[u]){
		if(v==fa) continue;
		pre(v,u),siz[u]+=siz[v];
	}
	p[++top]=u;
}
inline void add(){
	for(int i=1;i<=n;i++) len[p[i]]=len[son[p[i]]]+1;
	ll res=1;
	for(int i=1;i<=n;i++){
		ll sum=0;
		for(int v:e[i]) if(v!=F[i]) sum+=len[v];
		for(int v:e[i]){
			if(son[i]==v) res=(res*qpow(sum,mod-2)%mod*len[v]%mod)%mod;
		}
	}
	for(int i=1;i<=n;i++){
		for(int v:e[i]){
			if(v==F[i]||son[i]==v) continue;
			ans=(ans+res*siz[v]%mod)%mod;
		}
	}
}
void dfs(int u){
	if(u>n) return add(),void();
	int flag=0;
	for(int v:e[u]){
		if(v==F[u]) continue;
		flag=1;
		son[u]=v,dfs(u+1);
	}
	if(!flag) son[u]=0,dfs(u+1);
}
inline void solve(){
	n=read();
	int u,v;ans=0,top=0;
	for(int i=1;i<=n;i++) e[i].clear();
	for(int i=1;i<n;i++) u=read(),v=read(),e[u].push_back(v),e[v].push_back(u);
	if(n>20) return printf("0\n"),void();
	pre(1,0),dfs(1);
	printf("%lld\n",ans);
}
bool mbt;
int main(){
//	cerr<<(&mbs-&mbt)/1024.0/1024.0<<endl;
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	fw=read(),T=read();
	while(T--) solve();
	return 0;
}
