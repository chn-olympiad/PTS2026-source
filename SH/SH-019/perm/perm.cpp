#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
int lef[30005], rig[30005], a[30005], rem[30005], cnt, awa[30005];
int nxt[30005], lst[30005], fan[30005], fal[30005];
int findl(int u) {
	return (fal[u] == u) ? u : fal[u] = findl(fal[u]);
}
int findr(int u) {
	return (fan[u] == u) ? u : fan[u] = findr(fan[u]);
}
std::vector<int> perm(int n) {
	memset(nxt, 0, sizeof nxt);
	memset(lst, 0, sizeof lst);
	for(int i = 1; i <= n; ++i) {
		a[i] = -1;
	}
	for(int i = 1; i <= n; ++i) {
		nxt[i] = i + 1;
		lst[i] = i - 1;
		fan[i] = fal[i] = i;
	}
	fal[0] = 0, fan[n + 1] = n + 1;
	memset(rem, 0, sizeof rem);
	int pwp = n;
	lef[n] = rig[1] = n + 1;
	for(int i = n - 1; i >= 1; --i) {
		lef[i] = query(0, i - 1);
		if(lef[i] != lef[i + 1]) {
			a[i + 1] = lef[i];
			fan[i + 1] = nxt[i + 1];
			fal[i + 1] = lst[i + 1];
			if(lst[i + 1]) nxt[lst[i + 1]] = nxt[i + 1];
			if(nxt[i + 1] <= n) lst[nxt[i + 1]] = lst[i + 1];
			// if(i != n - 1) cout << 1 << " " << i + 1 << " contain 0 ~ " << lef[i + 1] - 1 << endl;
		}
		if(lef[i] == 0) {
			break;
		}
		pwp = i;
	}
	for(int i = 2; i <= pwp; ++i) {
		rig[i] = query(i - 1, n - 1);
		if(rig[i] != rig[i - 1]) {
			a[i - 1] = rig[i];
			fal[i - 1] = lst[i - 1];
			fan[i - 1] = nxt[i - 1];
			if(lst[i - 1]) nxt[lst[i - 1]] = nxt[i - 1];
			if(nxt[i - 1] <= n) lst[nxt[i - 1]] = lst[i - 1];
			// if(i != 2) cout << i - 1 << " " << n << " contain 0 ~ " << rig[i - 1] - 1 << endl;
		}
	}
	cnt = 0;
	for(int i = 1; i <= n; ++i) {
		if(a[i] != -1) {
			++rem[a[i]];
		}
	}
	for(int i = 0; i <= n - 1; ++i) {
		if(rem[i] == 0) {
			awa[++cnt] = i;
		}
	}
	int curp = 1;
	for(int i = pwp - 1; i <= n - 1; ++i) {
		if(lef[i] != lef[i + 1] && i != n - 1) {
			int J = i + 1, K = lef[i + 1] - 1;
			J = findl(J);
			while(awa[curp] <= K && curp <= cnt) {
				a[J] = awa[curp];
				fal[J] = lst[J];
				fan[J] = nxt[J];
				if(lst[J]) nxt[lst[J]] = nxt[J];
				if(nxt[J] <= n) lst[nxt[J]] = lst[J];
				++curp;
				J = lst[J];
			}
		}
	}
	for(int i = pwp; i >= 2; --i) {
		if(rig[i] != rig[i - 1] && i != 2) {
			int J = i - 1, K = rig[i - 1] - 1;
			J = findr(J);
			while(awa[curp] <= K && curp <= cnt) {
				a[J] = awa[curp];
				fal[J] = lst[J];
				fan[J] = nxt[J];
				if(lst[J]) nxt[lst[J]] = nxt[J];
				if(nxt[J] <= n) lst[nxt[J]] = lst[J];
				++curp;
				J = nxt[J];
			}
		}
	}
	for(int i = 1; i <= n; ++i) {
		if(a[i] == -1) {
			a[i] = awa[curp];
			++curp;
		}
	}
	vector <int> v;
	v.clear();
	for(int i = 1; i <= n; ++i) {
		v.push_back(a[i]);
		// cout << a[i] << " ";
	}
	// cout << "---" << endl;
    return v;
}