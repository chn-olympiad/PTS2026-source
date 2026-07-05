#include <bits/stdc++.h>
using namespace std;
#define I return
#define love 0
#define Sasuke ;
#define forever ;
#define ios cin.tie(0),cout.tie(0);
#define ll long long 
const int N = 5005,mod = 998244353;
vector<int> V[N];
ll n,t,son[N],dep[N],dp[N][2],len[N],faa[N],num[N],vis[N];
ll qp(ll a,ll b) {
	ll res = (ll)1,sum = a;
	while(b) {
		if(b & 1) res = (res * sum) % mod;
		sum = (sum * sum) % mod;
		b /= 2;
		
	}
	return res;
}
ll inv(ll v) {return qp(v,mod - 2) % mod; }
void dfs1(int u,int fa)
{
	faa[u] = fa;
	ll maxn = 0, c = 0,sum = 0;
	for(int i = 0; i < V[u].size(); i++) {
		   int v = V[u][i];
		   if(v == fa) continue;	   
		   dfs1(v,u);
		   son[u] += son[v] + 1;
		   maxn = max(son[v],maxn); 
		   sum += len[v];
	}
	for(int i = 0; i < V[u].size(); i++) {
		int v = V[u][i];
		if(v == fa) continue;
		len[u] += (len[v] + 1) * len[v] * inv(sum) % mod;
		num[v] = len[v] * inv(sum) % mod;
	}
	if(len[u] == 0) len[u] = 1;
}
ll get(int u) {
	vector<int> v;
	int x = u;
	while(x > 1) {
		v.push_back(x);
		x = faa[x];
	}
	ll cnt = v.size(),all = 0;
	for(int i = 0; i <= (1 << cnt) - 1; i++) {
		ll pos = 1,tot = 0;
		    for(int j = 0; j < cnt; j++) {
				if((1 << j) & i) pos = pos * num[v[j]] % mod;
				else pos = pos * (1 + mod - num[v[j]]) % mod,tot++;
			}
			all = (all + tot * pos % mod) % mod;
	}
	return all;
		
}
int main() {
   freopen("recollector.in","r",stdin);
   freopen("recollector.out","w",stdout);
   ios
   cin >> t;
   while(t--){ 
	   cin >> n;
   for(int i = 1; i <= n; i++) V[i].clear(),len[i] = 0,dep[i] = 0,son[i] = 0,faa[i] = 0,num[i] = 0,vis[i] = 0;
   int f = 1;
   for(int i = 1; i < n; i++) {
	   int u,v;
	   cin >> u >> v;
	   V[u].push_back(v);
	   V[v].push_back(u);
	   if(u != i || v != i + 1) f = 0;
   }
   if(f) {
	   cout << 0 << '\n';
	   break;
  }
   dfs1(1,0);
   ll ans = 0;
   for(int i = 2; i <= n; i++) {
	  ans =  (get(i) + ans) % mod;
	   }
	   for(int i = 1; i<= n; i++) cout << len[i] << '\n';
	   cout << ans << '\n';
   }
  
   I love Sasuke forever
}
/*
1
 8
1 2
 1 3
 2 4
 2 5
 2 6
 5 7
 3 8
 */
