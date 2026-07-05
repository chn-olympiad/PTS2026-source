#include <bits/stdc++.h>
#define ll long long
#define fi first
#define se second
using namespace std;
const int N = 1e5 + 10;

int c, n, m;
ll sum[N], f[N], b[N];
vector<int> e[N];

void dfs(int u, int fa){
	f[u] = 0, sum[u] = 0;
	for(auto v : e[u]){
		if(v == fa) continue;
		dfs(v, u);
		f[u] += sum[v];
		sum[u] += f[v];
	}
	if(!f[u]) f[u] = 1;
	sum[u] += f[u];
	b[u] = f[u];
	//cout << u << ' ' << f[u] << '\n';
}
int main(){
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(NULL);
	
	cin >> c;
	cin >> n;
	for(int i = 1, u, v;i < n;i++){
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	
	cin >> m;
	while(m--){
		int s, t, ox, oy, r;
		cin >> s >> t >> ox >> oy >> r;
		int lx, rx, ly, ry;
		if(!ox){
			lx = rx = s;
		} else {
			lx = s, rx = t;
		}
		if(!oy){
			ly = ry = t;
		} else {
			ly = s, ry = t;
		}
		//cout << lx << ' ' << rx << ' ' << ly << ' ' << ry << '\n';
		
		if(r == 1){
			cout << max(0, min(rx, ry) - max(lx, ly) + 1) << '\n';
		} else {
			ll ans = 0;
			for(int i = lx;i <= rx;i++){
				dfs(i, 0);
				sort(b + 1, b + 1 + n);
				for(int j = ly;j <= ry;j++){
					int p = upper_bound(b + 1, b + 1 + n, f[j]) - b - 1;
					//cout << j << ' ' << p << ' ' << n - p + 1 << '\n';
					if(n - p + 1 <= r) ans++;
				}
				//cout << '\n';
			}
			cout << ans << '\n';
		}
	}
	return 0;
}
/*
0
6
4 2
6 3
3 4
5 1
1 3
*/
