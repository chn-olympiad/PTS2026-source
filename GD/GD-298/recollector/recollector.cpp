#include <bits/stdc++.h>
using namespace std;
#define int long long
const int mod = 998244353;
int n,u,v,testid,T,Ans,len[500006],son[500006],val,ans[5006],sum[5006],dis[5006],f[500006];
vector<int> e[500006];
int power(int a,int b){
	int ans = 1;
	while(b){
		if(b&1) ans = ans*a%mod;
		b >>= 1;
		a = a*a%mod;
	}
	return ans;
}
void dfs1(int u,int fa){
	f[u] = fa;
	for(int &v:e[u]){
		if(v == fa) continue;
		dfs1(v,u);
	}
}
void dfs2(int u,int fa){
	int sum = 0;
	for(int &v:e[u]){
		if(v == fa) continue;
		dfs2(v,u);
		sum += len[v];
	}
	len[u] = len[son[u]]+1;
	if(sum) val = val*len[son[u]]%mod*power(sum,mod-2)%mod;
}
void dfs(int x){
	if(x == n+1){
		val = 1;
		int cnt = 0;
		for(int i = 1;i <= n; i++){
			int p = i;
			while(p != 1){
				int last = p;
				p = f[p];
				cnt += (last != son[p]);
			}
		}
		dfs2(1,0);
		Ans = (Ans+val*cnt%mod)%mod;
		return ;
	}
	if(e[x].size() == 1&&x != 1||e[x].size() == 0){
		son[x] = 0;
		dfs(x+1);
	}else{
		for(int &v:e[x]){
			if(v == f[x]) continue;
			son[x] = v;
			dfs(x+1);
		}
	}
}
void dfs3(int u,int fa){
	dis[u] = 1;
	for(int &v:e[u]){
		if(v == fa) continue;
		dfs3(v,u);
		sum[u] = (sum[u]+dis[v])%mod; 
	}
	for(int &v:e[u]){
		if(v == fa) continue;
		dis[u] = (dis[u]+dis[v]*((dis[v]*power(sum[u],mod-2))%mod)%mod)%mod;
	}
}
void dfs4(int u,int fa){
	for(int &v:e[u]){
		if(v == fa) continue;
		ans[v] = (ans[u]%mod*(dis[v]*power(sum[u],mod-2)%mod)%mod+(ans[u]+1)%mod*((sum[u]-dis[v]+mod)%mod*power(sum[u],mod-2)%mod)%mod)%mod;
		dfs4(v,u); 
	}
}
void solve(){
	Ans = 0;
	for(int i = 1;i <= n; i++){
		e[i].clear();
		son[i] = len[i] = f[i] = sum[i] = ans[i] = dis[i] = 0;
	}
	cin >> n;
	for(int i = 1;i <= n-1; i++){
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	if(n <= 20){
		dfs1(1,0);
		dfs(1);
		cout << Ans << endl; 
	}else{
		dfs3(1,0);
		dfs4(1,0);
		int Ans = 0;
		for(int i = 1;i <= n; i++)
			Ans = (Ans+ans[i])%mod;
		cout << Ans << endl; 
	}
}
main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin >> testid >> T;
	while(T--)
		solve();
	return 0;
}
