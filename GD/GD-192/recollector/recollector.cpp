#include <bits/stdc++.h>
#define MAXN 5007
using ll = long long;
using namespace std;
const int mod = 998244353;
int n;
vector<int> vec[MAXN];
int ivv[114514];
ll qpow(ll x,ll k){
	ll ret = 1;
	while(k){
		if(k&1)ret = ret*x%mod;
		x = x*x%mod; k>>=1;
	}
	return ret;
}
ll inv(ll x){return qpow(x,mod-2);}

ll dp[MAXN][MAXN];
ll pr[MAXN];
int siz[MAXN], hgt[MAXN];
void dfs(int x,int f){
	ll sum = 0; siz[x] = 1; hgt[x] = 0;
	for(int j : vec[x]){
		if(j==f)continue;
		dfs(j,x);
		siz[x] += siz[j];
		hgt[x] = max(hgt[x],hgt[j]);
	}
	hgt[x]++;
	vector<int> p;
	p.push_back(0);
	for(int j : vec[x])if(j!=f)p.push_back(j);
	int m = (int)p.size() - 1;
	if(m==0){
		dp[x][1]=1;
		return;
	}
	vector<vector<ll>> pre(p.size()+1, vector<ll>(siz[x]+2, 0));
	vector<int> psiz(p.size()+1, 0);
	pre[0][0]=1;
	vector<vector<ll>> suf(p.size()+1, vector<ll>(siz[x]+2, 0));
	vector<int> ssiz(p.size()+1, 0);
	suf[m+1][0]=1;
	for(int i=1;i<=m;i++){
		int idx = p[i];
		psiz[i] = psiz[i-1]+hgt[idx];
		for(int j=1;j<=psiz[i];j++){
			for(int k=max(1, j-psiz[i-1]);k<=min(j,hgt[idx]);k++){
				pre[i][j] += pre[i-1][j-k] * dp[idx][k]%mod;
				pre[i][j] %= mod;
			}
		}
		psiz[i] = psiz[i-1]+hgt[idx];
	}
	for(int i=m;i>=1;i--){
		int idx = p[i];
		ssiz[i] = ssiz[i+1]+hgt[idx];
		for(int j=1;j<=ssiz[i];j++){
			for(int k=max(1, j-ssiz[i+1]);k<=min(j,hgt[idx]);k++){
				suf[i][j] += suf[i+1][j-k] * dp[idx][k]%mod;
				suf[i][j] %= mod;
			}
		}
	}
	for(int i=1;i<=m;i++){
		int idx = p[i];
		for(int c=1;c<=hgt[idx];c++){
			for(int L=0;L<=psiz[i-1];L++){
				for(int R=0;R<=ssiz[i+1];R++){
					pr[idx] += dp[idx][c] * pre[i-1][L]%mod * suf[i+1][R]%mod
					* c%mod * ivv[c+L+R]%mod;
					pr[idx] %= mod;
					dp[x][c+1] += dp[idx][c] * pre[i-1][L]%mod * suf[i+1][R]%mod
					* c%mod * ivv[c+L+R]%mod;
					dp[x][c+1]%=mod;
				}
			}
		}
	}
} 
void solve(){
	cin>>n;
	for(int i=1;i<=n;i++){
		vec[i].clear();
		pr[i]=0; ivv[i] = inv(i);
		for(int j=0;j<=n;j++) dp[i][j]=0;
	}
	for(int i=1;i<n;i++){
		int u,v; cin>>u>>v;
		vec[u].push_back(v);
		vec[v].push_back(u);
	}
	dfs(1,0);
	ll ans = 0;
	for(int i=2;i<=n;i++){
		ans += (mod+1-pr[i])*siz[i]%mod;
		ans%=mod;
		//cerr<<i<<" "<<pr[i]<<"\n";
	}
	//cerr<<"\n"; 
	cout<<ans<<"\n";
}
int main(){
#ifndef SVK
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
#endif
	cin.tie(nullptr) -> sync_with_stdio(false);
	int c,T; cin>>c>>T;
	while(T--) solve();
	return 0;
}

