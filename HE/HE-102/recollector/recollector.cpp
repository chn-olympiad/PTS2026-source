#include<bits/stdc++.h> 
#define int long long
using namespace std;
int c, t, n;
const int mod = 998244353;
struct node{
	int to, next;
}ma[20007];
int head[5007], tot = 0, l[5007], ans[5007];
void add(int x, int y){
	ma[++tot].to = y;
	ma[tot].next = head[x];
	head[x] = tot;
}
int ksm(int a, int b){
	int ans = 1;
	while(b){
		if(b & 1){
			ans *= a;
			ans %= mod;
		}
		a *= a;
		a %= mod;
		b >>= 1;
	}
	return ans;
}
int dfs(int u, int fa){
	int sum = 0;
	for(int i = head[u];i;i = ma[i].next){
		if(ma[i].to == fa){
			continue;
		}
		int v = ma[i].to;
		sum += dfs(v, u);
	}
	for(int i = head[u];i;i = ma[i].next){
		if(ma[i].to == fa){
			continue;
		}
		int v = ma[i].to;
		int e = ksm(sum, mod - 2);
		l[u] += (l[v] + 1) * (l[v] == 0) ? 1 : l[v]  % mod * e % mod;
		l[u] %= mod;
//		ans[u] = (ans[v] + 1) * (sum - l[v]) % mod * e % mod;
//		ans[u] %= mod;
	}
	return l[u] == 0 ? 1 : l[u];
}
void dfs2(int u, int fa){
	int sum = 0;
	for(int i = head[u];i;i = ma[i].next){
		if(ma[i].to == fa){
			continue;
		}
		int v = ma[i].to;
		sum += l[v] == 0 ? 1 : l[v];
	}
	for(int i = head[u];i;i = ma[i].next){
		if(ma[i].to == fa) {
			continue;
		}
		int v = ma[i].to;
		int e = ksm(sum, mod - 2); 
		ans[v] += (ans[u] + 1) * (sum - (l[v] == 0) ? 1 : l[v]) % mod * e % mod;
		ans[v] %= mod;
		dfs2(v, u);
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin >> c >> t;
	while(t--){
		memset(head, 0, sizeof(head));
		tot = 0;
		memset(l, 0, sizeof(l));
		memset(ans, 0, sizeof(ans));
		cin >> n;
		for(int i = 1;i <= n - 1;++i){
			int u, v;
			cin >> u >> v;
			add(u, v);
			add(v, u);
		}
		if(c == 6 || c == 7){//ÌØÊâĞÔÖÊA 
			cout << 0 << endl;
			continue;
		}
		l[1] = dfs(1, -1);
		dfs2(1, -1);
		int sum = 0;
		for(int i = 1;i <= n;++i){
			sum += ans[i];
			sum %= mod;
		}
		cout << sum << endl;
	}
	return 0;
}
