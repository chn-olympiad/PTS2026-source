#include<bits/stdc++.h>
using namespace std;
#define int long long
const int kMaxN = 5005,mod = 998244353;
vector<int> v[kMaxN];
int f[kMaxN][kMaxN],ff[kMaxN][kMaxN],pre[kMaxN],dep[kMaxN],dp[kMaxN],p[kMaxN],u[kMaxN],inv[kMaxN],invv[kMaxN],ans[kMaxN];
int qpow(int x,int y){
	int ans  = 1,base = x;
	while(y){
		if(y&1){
			ans = (ans * base)%mod;
		}
		base = (base*base)%mod;
		y >>= 1;
	}
	return ans;
}
int ANS = 0;
void dfs(int x,int y){
	//cout << "!" << x << '\n';
	dep[x] = 1;
	f[x][0] = 1;
	int siz = v[x].size(),tot = 0,num = 0;
	for(int i = 0;i < v[x].size();i++){
		if(v[x][i] != y){
			dfs(v[x][i],x);
			p[v[x][i]] = dep[x];
			for(int j = tot;j >= 0;j--){
				for(int k = dep[v[x][i]];k >= 1;k--){
					f[x][j+k] = (f[x][j+k] + f[x][j]*f[v[x][i]][k])%mod; 
				}
				f[x][j] = f[x][j] * f[v[x][i]][0] % mod;
			}
			dep[x] = max(dep[x],dep[v[x][i]]+1);
			tot += dep[v[x][i]];
		}
		//cout << "::!!!!!!!!!!!!!!?" << x <<":"<<v[x][i]<< ":";
		//for(int j = 0;j <= tot;j++){
		//	cout << f[x][j] << " ";
		//}
		//cout << '\n';
	}
	for(int i = (siz-1);i >= 0;i--){
		if(v[x][i] != y){
			num++;
			u[v[x][i]] = 0;
			int lim = tot - dep[v[x][i]];
		//	cout << "!!!" << x << " " << v[x][i] << " " << lim << '\n';
			for(int k = 0;k <= dep[v[x][i]]+lim;k++){
				pre[k] = f[x][k];
			}
			for(int j = 0;j <= lim;j++){
				dp[j] = 0;
				bool vis = 0;
				for(int k = 0;k <= dep[v[x][i]];k++){
					//cout << "y" << j << " " << k << " " << f[x][k+j]<< " " << f[v[x][i]][k] << '\n';
					if(f[v[x][i]][k]&&!vis) dp[j] = f[x][k+j] * invv[v[x][i]] % mod,vis = 1;
					f[x][k+j] = (f[x][k+j]- dp[j] * f[v[x][i]][k] %mod+ mod)%mod;
				}
			}
			for(int k = 0;k <= dep[v[x][i]]+lim;k++){
				f[x][k] = pre[k];
			}
			//cout << "?" << x <<":" << v[x][i]<<"!";
			//for(int j = 0;j <= dep[x];j++){
		//		cout << dp[j] << " ";
			//}
			
			//cout << '\n';
			for(int j = 0;j <= lim;j++){
				for(int k = 0;k <= dep[v[x][i]];k++){
					u[v[x][i]] = (u[v[x][i]] + dp[j] * f[v[x][i]][k] % mod * (k) % mod * inv[j+k] )%mod;
					ff[x][k+1] = (ff[x][k+1] + dp[j] * f[v[x][i]][k] % mod * (k) % mod * inv[j+k] )%mod;
				}
			}
		}
	}
	bool vis = 0;
	for(int i = 0;i <= dep[x];i++){
		f[x][i] = ff[x][i];
		if(!vis&&f[x][i]) invv[x] = qpow(f[x][i],mod-2),vis = 1;
	}
	if(!num)f[x][1] = 1,invv[x] = 1;
}
void Dfs(int x,int y){
	ans[x] = (ans[y] + mod + 1 -u[x])%mod;
	ANS = (ANS + ans[x])%mod;
	for(int i = 0;i < v[x].size();i++){
		if(v[x][i] != y) Dfs(v[x][i],x);
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int t;
	cin >> t >> t;
	while(t--){
		int n;
		cin >> n;
		ANS = 0;
		for(int i = 0;i <= n;i++){
			v[i].clear();
			inv[i] = qpow(i,mod-2);
			for(int j = 0;j <= n;j++){
				f[i][j] =ff[i][j] =  0;
			}
		}
		for(int i = 1;i < n;i++){
			int x,y;
			cin >> x >> y;
			v[x].push_back(y);
			v[y].push_back(x);
		}
		dfs(1,0);
		u[1] = 1;
		Dfs(1,0);
		cout << ANS << '\n';
	}
}
