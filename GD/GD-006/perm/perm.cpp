#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
void init(int c, int t){}
vector<int> perm(int n){
	int ls = n, o;
	vector<int> ans(n, -1), vis(n, 0);
	vector<vector<pii>> vc(n);
	for (int i = 0;i < n;i ++){
		int p = i == n - 1 ? 0 : query(i + 1, n - 1);
		if (p < ls) ans[i] = ls = p;
		if (!p){o = i;break;}
	}ls = n;
	for (int i = n - 1;i > o;i --){
		int p = query(0, i - 1);
		if (p < ls) ans[i] = ls = p;
	}
	for (int i = 0, ls = -1;i < n;i ++)
	if (ans[i] != -1){
		if (ls + 1 < i) vc[max(ans[ls], ans[i])].emplace_back(ls, i);
		ls = i, vis[ans[i]] = 1;
	}
	for (int i = n - 1, j = n - 1;i >= 0;i --)
	for (auto [l, r] : vc[i])
	for (int p = l + 1;p < r;p ++){
		while (vis[j]) j --;
		ans[p] = j --;
	}return ans;
}