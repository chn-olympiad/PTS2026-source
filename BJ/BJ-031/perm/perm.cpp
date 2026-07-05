#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int MAXN = 3e4+5, INF = 1e9;

int pre[MAXN], suf[MAXN];
int cf[MAXN], lim[MAXN], mn[MAXN], mx[MAXN], vis[MAXN];
vector<int> vec[MAXN];

void init(int c, int t){ return; }

vector<int> perm(int n){
	vector<int> ans;
	ans.resize(n); n--;
	int p = n;
	for (int i=0; i<n; i++){
		int r = query(i+1, n);
		if (r > 0){ pre[i] = r; continue; }
		p = i; break;
	}
	for (int i=p; i<=n; i++) pre[i] = 0;
	for (int i=1; i<=p; i++) suf[i] = 0;
	for (int i=p+1; i<=n; i++){
		int r = query(0, i-1);
		suf[i] = r;
	}
	// output lim
	//for (int i=0; i<=n; i++) cout << pre[i] << " "; cout << "\n";
	//for (int i=0; i<=n; i++) cout << suf[i] << " "; cout << "\n";
	for (int i=0; i<=n; i++) lim[i] = -INF;
	cf[n] = pre[n];
	for (int i=n-1; i>=0; i--) cf[i] = max(cf[i+1], pre[i]);
	for (int i=0; i<=n; i++) lim[i] = max(lim[i], cf[i]);
	cf[0] = suf[0];	
	for (int i=1; i<=n; i++) cf[i] = max(cf[i-1], suf[i]);
	for (int i=0; i<=n; i++) lim[i] = max(lim[i], cf[i]);
	for (int i=0; i<=n; i++) vec[i].clear();
	for (int i=0; i<=n; i++) vec[lim[i]].push_back(i);
	for (int i=0; i<=n; i++) mn[i] = INF, mx[i] = -INF, vis[i] = 0;
	for (int i=0; i<=n; i++) mn[pre[i]] = min(mn[pre[i]], i), mx[suf[i]] = max(mx[suf[i]], i);
	int cur = n;
	for (int i=n; i>=0; i--){
		if (vec[i].size() == 0) continue;
		int o = 0;
		if (mn[i] < INF) o = mn[i], ans[o] = i;
		else if (mx[i] > -INF) o = mx[i], ans[o] = i;
		vis[i] = 1;
		for (int j=0; j<vec[i].size(); j++){
			int p = vec[i][j];
			if (p == o) continue;
			while (vis[cur] == 1) cur--;
			ans[p] = cur; vis[cur] = 1;
		}
	}
	return ans;
}