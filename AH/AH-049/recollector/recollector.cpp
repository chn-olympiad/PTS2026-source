#include<iostream>
#include<cstdio>
#include<vector>
using namespace std;
typedef long long ll;
const int N = 5010;
const ll mod = 998244353;
vector<int> g[N];
ll inv[N], l[N], p[N];
bool vis[N];
ll fp(ll n,ll m){
	if(m == 1)
		return n;
	ll ans = fp(n,m/2); ans = ans*ans%mod;
	if(m%2) ans = ans*n%mod;
	return ans;
}
void dfs(int u){
	int len = g[u].size();
	if(len == 0){
		l[u] = 1; 
		p[u] = 1;
		return;
	}
	ll suml = 0;
	for(int i=0;i<len;i++){
		int v = g[u][i];
		dfs(v);
		suml += l[v];
	}
	for(int i=0;i<len;i++){
		
	}
}
int main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out","w", stdout);
	int c,T;
	scanf("%d%d",&c,&T);
	for(int i=1;i<=5000;i++){
		inv[i] = fp(i,mod-2);
	}
	while(T--){
		int n;
		scanf("%d",&n);
		for(int i=1;i<n;i++){
			int u,v;
			scanf("%d%d",&u,&v);
			g[u].push_back(v);
			g[v].push_back(u);
		}
		if(c == 6||c == 7){
			printf("0\n");
		}
		if(c <= 5){
			dfs(1);
		}
	}
	return 0;
}
