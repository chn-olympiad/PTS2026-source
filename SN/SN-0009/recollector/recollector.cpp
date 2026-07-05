#include<bits/stdc++.h>

using namespace std;

typedef long long ll;

constexpr ll mod=998244353;

void veradd(ll& x,ll y){
	x+=y;
	if(x>=mod){
		x-=mod;
	}
}

ll add(ll x,ll y){
	veradd(x,y);
	return x;
}

ll ksm(ll a,int b){
	ll ans=1;
	while(b){
		if(b&1){
			ans=ans*a%mod;
		}
		a=a*a%mod;
		b>>=1;
	}
	return ans;
}

constexpr int maxn=5000;

ll inv[2*maxn+5];
ll dp[maxn+5][maxn+5];
vector<int> nxt[maxn+5];
int n;
ll ans;
int deg[maxn+5];
ll all[maxn+5];
ll tall[maxn+5];
ll lsall[maxn+5];
int sze[maxn+5];

void dfs(int now,int fa){
//	cerr<<now<<" "<<fa<<"\n";
	sze[now]=1;
	for(auto i:nxt[now]){
		if(i!=fa){
			dfs(i,now);
			sze[now]+=sze[i];
		}
	}
	for(int i=0;i<=sze[now];i++){
		dp[now][i]=0;
	}
	if(sze[now]==1){
		dp[now][1]=1;
		deg[now]=0;
	}
	else{
		for(int i=1;i<=sze[now];i++){
			all[i]=tall[i]=lsall[i]=0;
		}
		all[0]=1;
		deg[now]=0;
		for(auto son:nxt[now]){
			if(son!=fa){
				for(int i=0;i<=deg[now];i++){
					for(int j=0;j<=deg[son];j++){
						veradd(tall[i+j],all[i]*dp[son][j]%mod);
					}
				}
				deg[now]+=deg[son];
				for(int i=0;i<=deg[now];i++){
					all[i]=tall[i];
					tall[i]=0;
				}
			}
		}
		for(auto son:nxt[now]){
			if(son!=fa){
				for(int i=0;i<=deg[now];i++){
					lsall[i]=all[i];
				}
				int o=deg[now]-deg[son];
				int db=0;
				while(dp[son][db]==0){
					db++;
				}
				ll iv=ksm(dp[son][db],mod-2);
				for(int i=0;i<=o;i++){
					tall[i]=lsall[i+db]*iv%mod;
					for(int j=db;j<=deg[son];j++){
						veradd(lsall[i+j],mod-tall[i]*dp[son][j]%mod);
					}
				}
				for(int i=0;i<=deg[son];i++){
					for(int j=0;j<=o;j++){
						ll p=i*inv[i+j]%mod*dp[son][i]%mod*tall[j]%mod;
						veradd(ans,p*sze[son]%mod);
						veradd(dp[now][i+1],p);
					}
				}
				for(int i=0;i<=deg[now];i++){
					tall[i]=lsall[i]=0;
				}
			}
		}	
	}
	deg[now]++;
}

void solve(){
	cin>>n;
	for(int i=1;i<=n;i++){
		nxt[i].clear();
	}
	ans=0;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		nxt[u].push_back(v);
		nxt[v].push_back(u);
	}
	dfs(1,0);
	ans=mod-ans;
	if(ans==mod){
		ans=0;
	}
	for(int i=2;i<=n;i++){
		veradd(ans,sze[i]);
	}
	cout<<ans<<"\n";
}

signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(nullptr);
	int c,t;
	cin>>c>>t;
	for(int i=1;i<=2*maxn;i++){
		inv[i]=ksm(i,mod-2);
	}
	while(t--){
		solve();
	}
}

