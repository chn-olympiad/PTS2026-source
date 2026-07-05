#include <bits/stdc++.h>
using namespace std;
const int mxn = 255;
int Sub, n, m, a[mxn], b[mxn];
namespace Sub0{
	int hd, tp = 0, nxt[mxn], lst[mxn], st[mxn];
	bool chk(){
		int i, j;
		for(i = 1, j = hd; i <= m; i++, j = nxt[j]){
			if(a[j] != b[i]){
				return false;
			}
		}
		return true;
	}
	bool dfs(int len){
		if(len == m){
			return chk();
		}
		int u = hd, v = nxt[hd];
		st[++tp] = 1;
		nxt[u] = nxt[v]; lst[nxt[v]] = u;
		a[u] ^= a[v];
		hd = nxt[hd];
		if(dfs(len - 1)) return true;
		hd = lst[hd];
		a[u] ^= a[v];
		nxt[u] = v; lst[nxt[v]] = v;
		
		st[tp] = 2;
		v = lst[hd]; u = lst[v];
		nxt[u] = nxt[v]; lst[nxt[v]] = u;
		a[u] ^= a[v];
		hd = lst[hd];
		if(dfs(len - 1)) return true;
		hd = nxt[hd];
		a[u] ^= a[v];
		nxt[u] = v; lst[nxt[v]] = v;
		
		tp--;
		return false;
	}
	void solve(){
		int i;
		for(i = 1; i < n; i++){
			nxt[i] = i + 1; lst[i + 1] = i;
		}
		nxt[n] = 1; lst[1] = n;
		hd = 1; tp = 0;
		if(dfs(n)){
			printf("Yes\n");
			for(i = 1; i <= tp; i++){
				printf("%d ", st[i]);
			}
			printf("\n");
		}else{
			printf("No\n");
		}
	}
}
void solve(){
	int i, x = 0, y = 0;
	scanf("%d%d", &n, &m);
	for(i = 1; i <= n; i++){
		scanf("%d", &a[i]);
		x ^= a[i];
	}
	for(i = 1; i <= m; i++){
		scanf("%d", &b[i]);
		y ^= b[i];
	}
	if(x != y){
		printf("No\n"); return;
	}
	if(m == 1){
		printf("Yes\n");
		for(i = 1; i < n; i++){
			printf("1 ");
		}
		printf("\n");
		return;
	}
	Sub0::solve();
}
int main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int t = 1;
	scanf("%d%d", &Sub, &t);
	while(t--) solve();
	return 0;
}
