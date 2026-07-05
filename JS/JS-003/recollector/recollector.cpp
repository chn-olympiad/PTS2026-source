#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod = 998244353;
int qp(int p,int q){
	int ans = 1,pro = p;
	while(q){
		if(q&1)ans = ans*pro%mod;
		pro = pro*pro%mod;q>>=1;
	}
	return ans;
}
bool st;
int c,t,n;
int inv[5005];
vector<int>p[5005];
int dp[5005][5005];
int tmp[5005],g[5005],rec[5005];
int dep[5005];
int f[5005];
void dfs(int now,int fa){
	dep[now] = 1;
	int son = 0,mx = 0;
	for(auto x:p[now]){
		if(x == fa)continue;
		dfs(x,now);
		dep[now] = max(dep[now],dep[x]+1);
		if(dep[x]>mx)mx = dep[x],son = x;
	}
	vector<int>S;
	for(auto x:p[now]){
		if(x!=son and x!=fa)S.push_back(x);
	}
	// cong qian wang hou dp
	tmp[0] = 1;
	int sum = 0;
	for(auto x:S){
		for(int i = 0;i<=sum;i++){
			for(int j = 1;j<=dep[x];j++){
				g[i+j] = (g[i+j]+tmp[i]*dp[x][j])%mod;
			}
		}
		sum+=dep[x];
		for(int i = 0;i<=sum;i++)tmp[i]=g[i],g[i]=0;
	}
	// calculate heavy son
	for(int i = 0;i<=sum;i++){
		for(int j = 1;j<=mx;j++){
			int ff = j*inv[i+j]%mod;
			int cc = dp[son][j]*tmp[i]%mod*ff%mod;
	//		cout << " ?? " << now << " " << son << " " << j << " "<< tmp[i] << " " << cc << endl;
			dp[now][j+1] = (dp[now][j+1]+cc)%mod;
			f[son] = (f[son]+cc)%mod;
		}
	}
	// add heavy son
	for(int i = 0;i<=sum;i++){
		for(int j = 1;j<=mx;j++){
			g[i+j] = (g[i+j]+tmp[i]*dp[son][j])%mod;
		}
	}
	sum+=mx;
	for(int i = 0;i<=sum;i++)tmp[i] = g[i],g[i] = 0;
	for(int i = 0;i<=sum;i++)rec[i] = tmp[i];
	// roll back to light son
	for(auto x:S){
		
		sum -= dep[x];
		int p = -1;
		for(int i = 1;i<=dep[x];i++)if(dp[x][i]){p = i;break;}
		int Inv = qp(dp[x][p],mod-2);
		for(int i = 0;i<=sum;i++){

			g[i] = tmp[i+p];
			for(int j = p+1;j<=min(dep[x],i+p);j++){
	//			if(i==3)cout << " >> " << tmp[i+p] << " "<< dp[x][j] << " " << g[i+p-j] << endl;
				g[i] = (g[i]-dp[x][j]*g[i+p-j]%mod+mod)%mod;
			}
			g[i] = g[i]*Inv%mod;
		}
	//	cout <<" _---- " << p << " " << S.size() << " " << (713031682- 1ll*665496236*570425345%mod+mod)%mod*Inv%mod << endl;
	//	for(int i = 0;i<=sum+dep[x];i++)cout << tmp[i] << " ";cout << endl;
	//	for(int i = 0;i<=sum;i++)cout << g[i] << " ";cout << endl;
	///	for(int i = 0;i<=dep[son];i++)cout << dp[son][i] << " ";cout << endl;
		//for(int i = 0;i<=dep[x];i++)cout << " " << dp[x][i];cout << endl;
//		cout << " ?? " << g[sum]*dp[x][dep[x]]%mod << "    " << tmp[9] << endl;
/*
		for(int i = 0;i<=sum+dep[x];i++){
			int sum = 0;
			for(int j = 0;j<=dep[x];j++){
				if(i-j>=0)sum = (sum+dp[x][j]*g[i-j])%mod;
			}
//			cout << " >> " << i << " " << sum << " " << tmp[i] << endl;;
			assert(sum == tmp[i]);
		}
*/
		for(int i = 0;i<=sum;i++){
			for(int j = 1;j<=dep[x];j++){
				int ff = j*inv[i+j]%mod;
				int cc = dp[x][j]*g[i]%mod*ff%mod;
	//			cout <<" ?? " << now << " " << x << " " << i << " "<< j << " "<< g[i] << " " << cc << endl;
				dp[now][j+1] = (dp[now][j+1]+cc)%mod;
				f[x] = (f[x]+cc)%mod;
			}
		}
		for(int i = 0;i<=sum;i++)g[i] = 0;
		sum += dep[x];

	}
	for(int i = 0;i<=sum;i++)tmp[i] = g[i] = 0;
	if(!son)dp[now][1] = 1;
	//cout <<" >> " << now << " " << dep[now] << endl;
	//for(int i = 1;i<=dep[now];i++)cout << dp[now][i] << " ";cout << endl;
}
void dfs2(int now,int fa){
	for(auto x:p[now]){
		if(x==fa)continue;
		f[x] = (f[x]+f[now])%mod;
		dfs2(x,now);
	}
}
void solve(int id){
	for(int i = 0;i<=n;i++)for(int j = 0;j<=dep[i];j++)dp[i][j] = 0;
	for(int i = 0;i<=n;i++)p[i].clear(),f[i] = 0;
	cin >> n;
	for(int i = 1;i<n;i++){
		int a,b;cin >> a >> b;
		p[a].push_back(b),p[b].push_back(a);
	}
	dfs(1,1);
	for(int i = 2;i<=n;i++)f[i] = (mod+1-f[i]);
	dfs2(1,1);
	int ans = 0;for(int i = 1;i<=n;i++)ans = (ans+f[i])%mod;
	cout << ans << endl;
}
bool ed;
signed main(){
	//system("diff recollector7.ans recollector.out");
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	//cout << (&st-&ed)/1024/1024 << endl;
	inv[0] = 1;for(int i = 1;i<=5000;i++)inv[i] = qp(i,mod-2);
	cin >> c >> t;
	for(int i = 1;i<=t;i++)solve(i);
	return 0;
}/*

g++ recollector.cpp -o qwq -std=gnu++14 -fsanitize=address,undefined
g++ recollector.cpp -o qwq -std=gnu++14 -O2 -static

*/