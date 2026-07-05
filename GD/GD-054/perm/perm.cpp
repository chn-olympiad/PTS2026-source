#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
void init(int cas, int twt) {
	
} 
int query(int l, int r) ;
const int N = 3e4 + 5;
int a[N];
bool vis[N];
struct node {
	int pos, val;
} b[N]; int tot;
bool cmp(node a, node b) {
	return a.val > b.val;
}
vector<int> perm(int n) {
	for (int i = 0; i <= n; i++) a[i] = vis[i] = 0;
	tot = 0;
	int pos = n;
	for (int i = 0, lst = n; i < n; i++) {
		int val = (i == n - 1 ? 0 : query(i + 1, n - 1));
		if (val != lst) {
			a[i] = val;
			vis[val] = 1;
			if (val == 0) {
				pos = i; break;
			}
		} else {
			b[++tot] = {i, val};
		}
		lst = val;
	} 
	for (int i = n - 1, lst = n; i > pos; i--) {
		int val = (i == 0 ? 0 : query(0, i - 1));
		if (val != lst) {
			a[i] = val;
			vis[val] = 1;
		} else {
			b[++tot] = {i, val};
		}
		lst = val;
	}
	sort(b + 1, b + tot + 1, cmp);
	for (int i = n - 1, top = 1; i >= 0; i--) if (!vis[i]) {
		a[b[top].pos] = i, top++;
	}
	vector<int> ans;
	for (int i = 0; i < n; i++) ans.push_back(a[i]);
	return ans;
}
