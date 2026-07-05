#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
inline ll read(){
	ll c=0,f=1; char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		c=(c<<1)+(c<<3)+(ch^48);
		ch=getchar();
	}
	return c*f;
}
inline void write(ll x){
	if(x<0) putchar('-'),x=-x;
	if(x>9) write(x/10);
	putchar('0'+x%10);
}
const ll MOD=998244353;
const ll N=5009;
ll c,T;
ll n;
ll inv[N];
ll f[N][N],p[N][N],sz[N],res[N],tmp[N],h[N];
vector<ll> to[N];
void clear(){
	for(ll i=0;i<=n;i++){
		to[i].clear();
		sz[i]=0;
		res[i]=0;
		tmp[i]=0;
		h[i]=0;
	}
	for(ll i=0;i<=n;i++){
		for(ll j=0;j<=n;j++){
			p[i][j]=0;
			f[i][j]=0;
		}
	}
}
void init(){
	inv[1]=1;
	for(ll i=2;i<N;i++){
		inv[i]=MOD-MOD/i*inv[MOD%i]%MOD;
	}
}
void dfs1(ll u,ll fa){
	sz[u]=1;
	for(ll v:to[u]){
		if(v==fa) continue;
		dfs1(v,u);
		sz[u]+=sz[v];
		h[u]=max(h[v],h[u]);
	}
	h[u]++;
}
ll cnt1,cnt2;
void dfs2(ll u,ll fa){
	for(ll v:to[u]){
		if(v==fa) continue;
		dfs2(v,u);
	}
	// cout<<"node_id: "<<u<<endl;
	ll cur=0;
	// for(ll i=0;i<=sz[u];i++) tmp[i]=0;
	// tmp[0]=1;
	// for(ll i=0;i<to[u].size();i++){

	// }
	for(ll v:to[u]){
		if(v==fa) continue;
		cur+=h[v];
	}
	// for(ll i=0;i<=h[u];i++){
	// 	cout<<tmp[i]<<" ";
	// }
	// cout<<endl;

	for(ll v:to[u]){
		if(v==fa) continue;
		p[v][0]=1;
		for(ll w:to[u]){
			if(w==fa) continue;
			if(v==w) continue;
			for(ll j=cur;j>=0;j--){
				p[v][j]=0;
				for(ll i=1;i<=min(j,h[w]);i++){
					p[v][j]+=f[w][i]*p[v][j-i]%MOD;
					cnt1++;
					if(p[v][j]>=MOD) p[v][j]-=MOD;
				}
			}
		}
	}

	
	if(to[u].size()==1&&(u!=1)){
		f[u][1]=1;
		return;
	}
	// for(ll v:to[u]){
	// 	if(v==fa) continue;
	// 	cout<<v<<": ";
	// 	for(ll i=0;i<=h[u];i++){
	// 		cout<<p[v][i]<<" ";
	// 	}
	// 	cout<<endl;
	// }

	for(ll v:to[u]){
		if(v==fa) continue;
		for(ll tt=to[u].size()-1;tt<=cur;tt++){
			for(ll i=1;i<=min(tt,h[v]);i++){
				ll s=tt-i;
				ll pp=i*f[v][i]%MOD;
				ll now=pp*inv[i+s]%MOD*p[v][s]%MOD;
				// cout<<"f "<<v<<" "<<i<<" "<<s<<" "<<now<<endl;
				res[v]+=now;
				f[u][i+1]+=now;
				if(res[v]>=MOD) res[v]-=MOD;
				if(f[u][i+1]>=MOD) f[u][i+1]-=MOD;
				cnt2++;
			}
		}
		// for(ll i=1;i<=h[v];i++){
		// 	ll pp=i*f[v][i]%MOD;
		// 	for(ll s=0;s+i<=cur;s++){
		// 		ll now=pp*inv[i+s]%MOD*p[v][s]%MOD;

		// 		// ll now=0;
		// 		// cout<<"f "<<v<<" "<<i<<" "<<s<<" "<<now<<endl;
		// 		res[v]+=now;
		// 		f[u][i+1]+=now;
		// 		if(res[v]>=MOD) res[v]-=MOD;
		// 		if(f[u][i+1]>=MOD) f[u][i+1]-=MOD;
		// 	}
		// }
	}


	// cout<<"f[u]"<<endl;
	// for(ll i=1;i<=h[u];i++){
	// 	cout<<f[u][i]<<" ";
	// }
	// cout<<endl;
}
void solve(){
	clear();
	n=read();
	for(ll i=1;i<=n-1;i++){
		ll u=read(),v=read();
		to[u].emplace_back(v);
		to[v].emplace_back(u);
	}
	dfs1(1,0);
	// for(ll i=1;i<=n;i++){
	// 	cout<<i<<" "<<h[i]<<" "<<sz[i]<<endl;
	// }
	dfs2(1,0);
	// cout<<"res"<<endl;
	// for(ll i=1;i<=n;i++){
	// 	cout<<res[i]<<" "<<sz[i]<<endl;
	// }
	// cout<<endl;
	ll ans=0;
	for(ll i=2;i<=n;i++){
		ans+=(sz[i])*(MOD+1-res[i])%MOD;
		if(ans>=MOD) ans-=MOD;
	}
	write(ans),puts("");
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	c=read(),T=read();
	init();
	while(T--){
		solve();
	}
	return 0;
}