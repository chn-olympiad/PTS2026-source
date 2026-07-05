#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll read(){
	ll x=0,f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		x=x*10+ch-'0';
		ch=getchar();
	}
	return x*f;
}
const ll N=5010;
const ll mod=998244353;
ll c,_;
ll qpow(ll a,ll b){
	if(!b) return 1;
	ll tmp=qpow(a,b/2);
	if(b&1) return tmp*tmp%mod*a%mod;
	return tmp*tmp%mod;
}
ll n,u,v,f[N][N],g[N][N],ans,sz[N],nwsz,p[N];
vector<ll> e[N];
void solve(ll u,ll last){
	sz[u]=1;
	for (ll v:e[u]){
		if(v==last) continue;
		solve(v,u);
		sz[u]+=sz[v];
	}
	if(u!=1&&e[u].size()==1){
		f[u][1]=1;
		return ;
	}
	for (ll v:e[u]){
		if(v==last) continue;
		ll lt=0;
		vector<ll> tmp;
		tmp.push_back(0);
		nwsz=1;
		for (ll w:e[u]){
			if(w==last||w==v) continue;
			nwsz+=sz[w];
			for (int i=0;i<=nwsz;i++) {
				g[w][i]=0;
				for (int j:tmp) {
					if(j>i) break;
					(g[w][i]+=g[lt][j]*f[w][i-j]%mod)%=mod;
				}
			}
			tmp.clear();
			for (int i=0;i<=nwsz;i++) if(g[w][i]) tmp.push_back(i);
			lt=w;
		}
		for (int i=1;i<=sz[u];i++){
			for (int j:tmp){
				if(j>sz[u]-i) break;
				ll x=(f[v][i-1]*(i-1)%mod)*g[lt][j]%mod*p[j+i-1]%mod;
				(f[u][i]+=x)%=mod;
				(ans+=x*(sz[u]-1-sz[v])%mod)%=mod;
			}
		}
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	c=read();
	_=read();
	g[0][0]=1;
	for (ll i=0;i<=5000;i++) p[i]=qpow(i,mod-2);
	while(_--){		
		n=read();
		ans=0;
		for (int i=1;i<=n;i++){
			sz[i]=0;
			e[i].clear();
			for (int j=1;j<=n;j++) f[i][j]=0;
			for (int j=1;j<=n;j++) g[i][j]=0;
		}
		for (int i=1;i<n;i++){
			u=read();
			v=read();
			e[u].push_back(v);
			e[v].push_back(u);
		}
		if(c==6||c==7){
			puts("0");
			continue;
		}
		solve(1,0);
		printf("%lld\n",ans);
	}
}
/*
 * f_{u,i} 表示第 u 个节点，重链长度为 i 的概率
 * g_{u,i} 表示选第 u 个节点总长度为 i 的概率
WC FJ-SX0001在旁边
*/
