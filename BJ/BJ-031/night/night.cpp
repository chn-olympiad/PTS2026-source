#include<bits/stdc++.h>
using namespace std;
const int MAXN = 505;

int c, t, n, m, flg;
int a[MAXN], b[MAXN];
vector<int> ans;

void dfs(const vector<int> a, const vector<int> op){
	if (flg == 1) return;
	int siz = a.size()-1;
	if (siz == m){
		int f = 1;
		for (int i=1; i<=m; i++) f &= (a[i] == b[i]);
		if (f == 1){ ans = op; flg = 1; return; }
		return;
	}
	vector<int> r, q;
	r.resize(siz);
	for (int i=3; i<=siz; i++) r[i-2] = a[i];
	r[siz-1] = a[1]^a[2];
	q = op;
	q.push_back(1);
	dfs(r, q);
	for (int i=siz-2; i>=1; i--) r[i+1] = a[i];
	r[1] = a[siz-1]^a[siz];
	q.pop_back();
	q.push_back(2);
	dfs(r, q);
}

int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	scanf("%d%d", &c, &t);
	while (t--){
		scanf("%d%d", &n, &m);
		for (int i=1; i<=n; i++) scanf("%d", &a[i]);
		for (int i=1; i<=m; i++) scanf("%d", &b[i]);
		if (c >= 0 && c <= 6){
			int s = 0, s_ = 0;
			for (int i=1; i<=n; i++) s ^= a[i];
			for (int i=1; i<=m; i++) s_ ^= b[i];
			if (s != s_){ printf("No\n"); continue; }
			printf("Yes\n");
			for (int i=1; i<=n-m; i++) printf("1 ");
			printf("\n");
			continue;
		}
		flg = 0;
		vector<int> r, q;
		r.resize(n+1); q.resize(0); flg = 0;
		for (int i=1; i<=n; i++) r[i] = a[i];
		dfs(r, q);
		if (flg == 0) printf("No\n");
		else{
			printf("Yes\n");
			for (int i=0; i<ans.size(); i++) printf("%d ", ans[i]);
			printf("\n");
		}
	}
	return 0;
}