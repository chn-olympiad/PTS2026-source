#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

void init(int c, int T){
	return;
}
vector<int> perm(int n){
	vector<int> pre(n, 0), suf(n, 0);
	int p = 0;
	for (p = 0; p < n - 1; p++){
		pre[p] = query(p + 1, n - 1);
		if (! pre[p]) break;
	}
	for (int i = n - 1; i > p; suf[i] = query(0, i - 1), -- i ) ;
	vector<int> Ans(n);
	set<int> st; st.clear();
	Ans[p] = 0;
	for (int i = 0; i < n; i++){
		if (i != p) st.insert(i);
	}
	int l = p, r = p;
	for (int i = 1; i < n; i++){
		while (l && pre[l - 1] <= i) -- l;
		while (r < n - 1 && suf[r + 1] <= i) ++ r;
		if (pre[l] == i) Ans[l] = i, st.erase(l);
		else if (suf[r] == i) Ans[r] = i, st.erase(r);
		else{
			int pos = * st.lower_bound(l);
			Ans[pos] = i, st.erase(pos);
		}
	}
	return Ans;
}