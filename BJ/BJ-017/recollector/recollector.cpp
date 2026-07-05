#include<bits/stdc++.h>
using namespace std;
const int MX = 5005,MOD = 998244353;
vector<int > tr[MX];
int f[MX][MX],g[MX][MX];
int sz[MX],ht[MX];
int A[MX],B[MX];
void add(int &x,int y){
	if(y >= MOD)y -= MOD;
	x = (x + y) % MOD;
}
int ksm(int a,int b){
	int ret = 1;
	while(b){
		if(b & 1)ret = 1ll * ret * a % MOD;
		a = 1ll * a * a % MOD;
		b >>= 1;
	}
	return ret;
}
int iv[MX];int n;
int inv(int x){
	if(x == 0)return 0;
	if(x <= n)return iv[x];
	return ksm(x,MOD - 2);
}
int sum[MX],cnt[MX],tmp[MX];
void dfs(int x,int fa){
	if(tr[x].size() == 1 && fa != x){
		f[x][1] = 0;g[x][1] = 1;ht[x] = 1;sz[x] = 1;return;
	}
	sz[x] = 1;
	vector<int > cur;
	for(auto it : tr[x]){
		if(it == fa)continue;
		dfs(it,x);
		cur.push_back(it);sz[x] += sz[it];ht[x] = max(ht[x],ht[it] + 1);
	}
	int csum = 0;
	for(int Q = 1;Q <= cur.size();Q++){
		cnt[0] = 1;csum = 0;
		for(int it = 0;it < cur.size();it++){
			int ch = cur[it];
			if(it + 1 != cur.size()){
				for(int i = 0;i <= csum;i++)
					for(int j = 0;j <= ht[ch];j++){
						add(tmp[i + j],1ll * sum[i] * g[ch][j] % MOD + 1ll * (f[ch][j] + sz[ch]) * g[ch][j] % MOD * cnt[i] % MOD);
					}
				for(int i = 0;i <= csum + ht[ch];i++){sum[i] = tmp[i];tmp[i] = 0;}
				for(int i = 0;i <= csum;i++)
					for(int j = 0;j <= ht[ch];j++)
						add(tmp[i + j],1ll * cnt[i] * g[ch][j] % MOD);
				for(int i = 0;i <= csum + ht[ch];i++){cnt[i] = tmp[i];tmp[i] = 0;}
				csum += ht[ch];
			}
			else{
				for(int i = 0;i <= csum;i++)
					for(int j = 0;j <= ht[ch];j++){
						int probs = 1ll * g[ch][j] * j % MOD * inv(i + j) % MOD;
						int cprobs = 1ll * cnt[i] * probs % MOD;
						add(f[x][j + 1],1ll * sum[i] * probs % MOD);
						add(f[x][j + 1],1ll * f[ch][j] * cprobs % MOD);
						add(g[x][j + 1],1ll * cprobs % MOD);
					}
			}
		}
		for(int i = 0;i <= csum;i++)sum[i] = cnt[i] = 0;
		int xc = cur[0];
		cur.erase(cur.begin());cur.push_back(xc);
	}
	for(int i = 0;i <= ht[x];i++)f[x][i] = 1ll * f[x][i] * inv(g[x][i]) % MOD;
}
int main(){
	ios :: sync_with_stdio(false);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;cin >> c >> t;
	while(t--){
		cin >> n;
		for(int i = 1;i < n;i++){
			int u,v;cin >> u >> v;tr[u].push_back(v);tr[v].push_back(u);
		}
		for(int i = 1;i <= n;i++)iv[i] = ksm(i,MOD - 2);
		memset(f,0,sizeof(f));memset(g,0,sizeof(g));
		memset(sz,0,sizeof(sz));memset(ht,0,sizeof(ht));
		dfs(1,1);
		int ans = 0,sum = 0;
		for(int i = 0;i <= n;i++)add(ans,1ll * f[1][i] * g[1][i] % MOD);
		cout << ans << '\n';
		for(int i = 1;i <= n;i++)tr[i].clear();
	}
	return 0;
}