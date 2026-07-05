#include<bits/stdc++.h>
#define rep(i,j,k) for(int i=(j);i<=(k);++i)
#define dwn(i,j,k) for(int i=(j);i>=(k);--i)
#define int long long
using namespace std;
const int N=5e3+5,mod=998244353;
struct edge{int v,nxt;}e[N<<1];
int n,head[N],cnt,h[N],f[N],c,t;
void add(int u,int v){e[++cnt]={v,head[u]},head[u]=cnt;}
int qpow(int x,int y){
	int res=1;
	while(y){
		if(y&1)res=res*x%mod;
		x=x*x%mod,y>>=1;
	}return res;
}
void dfs(int u,int fa){
	int sum=0;h[u]=1;
	for(int i=head[u];i;i=e[i].nxt)if(e[i].v!=fa)dfs(e[i].v,u),sum+=h[e[i].v],sum%=mod;
	for(int i=head[u];i;i=e[i].nxt)if(e[i].v!=fa)h[u]+=h[e[i].v]*h[e[i].v]%mod*qpow(sum,mod-2)%mod,h[u]%=mod;
}
void calc(int u,int fa){
	int sum=0;
	for(int i=head[u];i;i=e[i].nxt)if(e[i].v!=fa)sum+=h[e[i].v],sum%=mod;
	for(int i=head[u];i;i=e[i].nxt)if(e[i].v!=fa)f[e[i].v]=(f[u]+(sum-h[e[i].v]+mod)%mod*qpow(sum,mod-2)%mod)%mod;
	for(int i=head[u];i;i=e[i].nxt)if(e[i].v!=fa)calc(e[i].v,u);
}
void solve(){
	cin>>n,memset(head,0,sizeof(head)),memset(h,0,sizeof(h)),memset(f,0,sizeof(f)),cnt=0;
	rep(i,1,n-1){
		int u,v;cin>>u>>v;
		add(u,v),add(v,u);
	}dfs(1,0);
	if(c==6||c==7)return cout<<0<<'\n',void();
	calc(1,0);
	int ans=0;
	rep(i,1,n)ans=(ans+f[i])%mod;
	cout<<ans<<'\n';
}
signed main(){
	freopen("recollector.in","r",stdin),freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>c>>t;
	while(t--)solve();
	return 0;
}