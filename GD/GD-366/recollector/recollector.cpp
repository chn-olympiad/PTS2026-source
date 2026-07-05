#include<bits/stdc++.h>
using namespace std;
using ll = long long;
const int maxn = 5010,mod = 998244353;
vector<int> e[maxn];
int siz[maxn];
ll ans,dp[maxn][maxn];
ll q[maxn][maxn],h[maxn][maxn],f[maxn][maxn];
ll sq(ll x){
	return x * x % mod;
}
ll qp(ll a,ll k){
	if(!k)return 1;
	ll t = sq(qp(a,k >> 1));
	if(k & 1)return t * a % mod;
	return t;
}
ll inv[maxn];
void dfs(int x,int fa){
	siz[x] = 1;
	int cnt = 0;
	q[0][0] = 1;
	for(int i:e[x])
		if(i != fa){
			dfs(i,x);
			siz[x] += siz[i];
		} 
	memset(q[0]+1,0,siz[x] << 3);
	q[0][0] = 1;
	for(int i:e[x])
		if(i != fa){
			++cnt;
			q[cnt][0] = 0;
			for(int j = siz[x];j;j--){
				q[cnt][j] = 0;
				for(int k = 1;k <= siz[i];k++)
					q[cnt][j] = (q[cnt][j] + q[cnt-1][j-k] * dp[i][k] % mod) % mod;
			}
		}
	memset(dp[x],0,(siz[x] << 3) + 8);
	if(!cnt){
		dp[x][1] = 1;
		return;
	}
	memset(h[cnt+1]+1,0,siz[x] << 3);
	h[cnt+1][0] = 1;
	int p = cnt;
	for(int i = e[x].size() - 1;i >= 0;i--)
		if(e[x][i] != fa){
			h[p][0] = 0;
			for(int j = siz[x];j;j--){
				h[p][j] = 0;
				for(int k = min(siz[e[x][i]],j);k;k--)
					h[p][j] = (h[p][j] + h[p+1][j-k] * dp[e[x][i]][k] % mod) % mod;
			}
			--p;
		}
	p = 0;
	for(int i = 1;i <= cnt;i++){
		for(int j = 0;j <= siz[x];j++){
			f[i][j] = 0;
			for(int k = 0;k <= j;k++)
				f[i][j] = (f[i][j] + q[i-1][k] * h[i+1][j-k] % mod) % mod;
		}
	}
	for(int i:e[x])
		if(i != fa){
			++p;
			for(int j = 1;j <= siz[i];j++){
				if(!dp[i][j])continue; 
				for(int k = 0;k <= siz[x];k++){ 
					dp[x][j+1] = (dp[x][j+1] + dp[i][j] * f[p][k] % mod * j % mod * inv[j+k] % mod) % mod;
					ans = (ans + dp[i][j] * f[p][k] % mod * j % mod * inv[j+k] % mod * (siz[x] - siz[i] - 1) % mod) % mod;
				}
			}
		}
}
void init(){
	inv[1] = 1;
	for(int i = 2;i < maxn;i++)
		inv[i] = (mod - mod / i) * inv[mod%i] % mod; 
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	init();
	int c,t;
	scanf("%d%d",&c,&t);
	while(t--){
		int n;
		scanf("%d",&n);
		for(int i = 1;i <= n;i++)
			e[i].clear();
		for(int i = 1;i < n;i++){
			int u,v;
			scanf("%d%d",&u,&v);
			e[u].push_back(v);
			e[v].push_back(u);
		}
		ans = 0;
		dfs(1,0);
		printf("%lld\n",ans);
	}
}
