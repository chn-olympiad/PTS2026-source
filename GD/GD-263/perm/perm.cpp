#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
#define eb emplace_back
#define ep emplace
#define fi first
#define se second
#define lbd lower_bound
#define ubd upper_bound
#define all(a) (a).begin(), (a).end()
typedef long long ll; typedef pair<int, int> pii;
template <typename T, typename U> T ckmx(const T &x, U &y) { return x = max(x, (T)y); }
template <typename T, typename U> T ckmn(const T &x, U &y) { return x = min(x, (T)y); }

#define file(a) freopen(#a ".in", "r", stdin), freopen(#a ".out", "w", stdout)

int Sub, Cas;

void init(int c, int t) { Sub = c, Cas = t; }

vector<int> perm(int n) {
	vector<int> vec(n), vis(n); int m = 0;
	vis[vec[0] = query(1, n - 1)] = 1; if(!vec[0]) m = 0;
	vis[vec[n - 1] = query(0, n - 2)] = 1; if(!vec[n - 1]) m = n - 1;
	for(int i = n - 3, lst = vec[n - 1]; i >= m; i--) {
		int res = query(0, i);
		if(res != lst) vis[vec[i + 1] = res] = 1, lst = res;
		else vec[i + 1] = -1;
		if(!res) { m = i + 1; break; }
	} for(int i = 2, lst = vec[0]; i <= m; i++) {
		int res = query(i, n - 1);
		if(res != lst) vis[vec[i - 1] = res] = 1, lst = res;
		else vec[i - 1] = -1;
	}  vector<int> lim(vec); vector<pii> task;
	for(int i = 1; i < m; i++) if(!~lim[i]) lim[i] = lim[i - 1], task.eb(lim[i], i);
	for(int i = n - 2; i > m; i--) if(!~lim[i]) lim[i] = lim[i + 1], task.eb(lim[i], i);
	sort(all(task), greater<pii>());
	int p = n - 1;
	for(auto x : task) { while(vis[p]) p--; vec[x.se] = p--; }
	return vec;
}
