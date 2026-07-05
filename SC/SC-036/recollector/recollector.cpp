#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const int N=5005,P=998244353;
inline ll ksm(ll a,int b){
	ll res=1;
	while(b){
		if(b&1)res=res*a%P;
		a=a*a%P,b>>=1;
	}
	return res;
}
inline void Add(int &u,int v){(u+=v)>=P&&(u-=P);}
bool Mst;
int n;
vector<int>e[N];
int f[N][N],g[N],h[N],ng[N];
int mad[N],siz[N];
ll dinv[N];
ll ans;
void dfs(int u,int fa){
	if(fa)e[u].erase(find(e[u].begin(),e[u].end(),fa));
	mad[u]=1;siz[u]=1;
	int sumd=0;
	for(auto v:e[u]){
		dfs(v,u);
		mad[u]=max(mad[u],mad[v]+1);
		sumd+=mad[v];
		siz[u]+=siz[v];
	}
	for(int i=0;i<=mad[u];i++)f[u][i]=0;
	if(mad[u]==1){
		f[u][1]=1;
		return ;
	}
	for(int i=0;i<=sumd;i++){
		g[i]=0;
	}
	g[0]=1;
	int nsz=0;
	for(auto v:e[u]){
		for(int i=0;i<=nsz+mad[v];i++){
			h[i]=0;
		}
		for(int i=0;i<=nsz;i++){
			for(int j=0;j<=mad[v];j++){
				Add(h[i+j],1ll*g[i]*f[v][j]%P);
			}
		}
		nsz+=mad[v];
		for(int i=0;i<=nsz;i++){
			g[i]=h[i];
		}
	}
	for(auto v:e[u]){
		int now=sumd-mad[v];
		for(int i=0;i<=now;i++){
			ng[i]=0;
		}
		int fir=-1;
		for(int i=0;i<=mad[v];i++)if(f[v][i]){
			fir=i;
			break;
		}
		ll pv=ksm(f[v][fir],P-2)%P;
		for(int i=fir;i<=now+fir;i++){
			ll res=g[i];
			for(int j=1;fir+j<=mad[v];j++){
				if(i-fir-j<0)continue;
				res-=1ll*f[v][fir+j]*ng[i-fir-j]%P;
			}
			ng[i-fir]=(res%P+P)*pv%P;
		}
//		ll pv=ksm(f[v][mad[v]],P-2);
//		for(int i=0;i<=now;i++){
//			ll res=g[i];
//			for(int j=1;j<=mad[v];j++){
//				res-=1ll*ng[i-j]*f[v][j]%P;
//			}
//		}
//		for(int i=now;i>=0;i--){
//			int num=sumd-(now-i);
//			ll res=g[num];
//			for(int j=i+1;j<=now;j++){
//				res-=1ll*ng[j]*f[v][num-j]%P;
//			}
//			ng[i]=(res%P+P)%P*pv%P;
//		}
		ll res=0;
		for(int i=0;i<=mad[v];i++){
			for(int j=0;j<=now;j++){
				ll kv=1ll*f[v][i]*ng[j]%P*dinv[i+j]%P;
				res+=kv*j%P;
				Add(f[u][i+1],kv*i%P);
			}
		}
		ans+=res%P*siz[v]%P;
	}
}
void solve(){
	cin>>n;
	for(int i=1;i<=n;i++)e[i].clear();
	dinv[1]=1;
	for(int i=2;i<=n;i++){
		dinv[i]=dinv[P%i]*(P-P/i)%P;
	}
	int u,v;
	for(int i=1;i<n;i++){
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	ans=0;
	dfs(1,0);
	cout<<ans%P<<"\n";
}
bool Med;
int main(){
	cerr<<(&Mst-&Med)/1024.0/1024.0<<"??\n";
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int sub,T;
	cin>>sub>>T;
	while(T--)solve();
	return 0;
}