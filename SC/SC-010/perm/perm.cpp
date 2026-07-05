#include "perm.h"

#include <bits/stdc++.h>
using namespace std;
int A, B;
void init(int c, int t) {
	A = B = 0;
	if (c == 9 || c == 10) A = 1;
	else if (c == 11 || c == 12) B = 1;
    return;
}

const int N = 3e4 + 10;
int n, p0;
int v1[N], v2[N];

vector<int> ans;
void AskL(int l, int r) {
	if (l > r) return;
	int ret = query(l, n - 1);
	if (ret == v1[r + 1]) {
		for (int i = l; i <= r; i++) v1[i] = ret;
		return;
	}
	v1[l] = ret;
	if (l == r) {
		ans[l] = v1[r + 1];
		return;
	}
	int mid = (l + r) >> 1;
	AskL(mid + 1, r), AskL(l + 1, mid);
	if (v1[l] != v1[l + 1]) ans[l] = v1[l + 1];
}
void AskR(int l, int r) {
	if (l > r) return;
	// cerr << l << " " << r << "\n";
	int ret = query(0, r);
	if (ret == v2[l - 1]) {
		for (int i = l; i <= r; i++) v2[i] = ret;
		return;
	}
	v2[r] = ret;
	if (l == r) {
		// cerr << l << " " << ret << " " << v2[l - 1] << "\n";
		ans[r] = v2[l - 1];
		return;
	}
	int mid = (l + r) >> 1;
	AskR(l, mid);
	AskR(mid + 1, r - 1);
	if (v2[r] != v2[r - 1]) ans[r] = v2[r - 1];
}

struct Seg {
	int l, r, id;
} seg[N];

int buc[N];

std::vector<int> perm(int _n) {
	n = _n;
	vector<int>().swap(ans); ans.resize(n);
	for (int i = 0; i < n; i++) ans[i] = -1, seg[i] = { 0, n - 1, i }, v1[i] = v2[i] = 0;
	p0 = -1;
	if (A == 0) {
		int l = 0, r = n - 1;
		while (l <= r) {
			int mid = (l + r) >> 1, ret = query(l, mid);
			// cerr << l << " " << mid << " " << ret << "\n";
			if (ret) r = mid - 1;
			else l = mid + 1;
		}
		p0 = l;
		// cerr << p0 << "\n";
	}
	else p0 = 0;
	ans[p0] = 0;
	if (B) {
		memset(buc, 0, sizeof (buc));
		int l1 = p0, l2 = n - 1 - p0;
		if (l1 < l2) {
			v1[0] = n;
			if (p0 > 0 && p0 < n - 1) v1[p0] = query(p0, n - 1);
			else if (p0 == n - 1) v1[n - 1] = 1;
			AskL(1, p0 - 1);
			if (p0 && v1[0] != v1[1]) ans[0] = v1[1];
			for (int i = 0; i < n; i++) if (ans[i] != -1) buc[ans[i]] = 1;
			for (int i = p0 + 1, now = 0; i < n; i++) {
				while (buc[now]) now++;
				ans[i] = now;
				buc[now] = 1;
			}
		}
		else {
			v2[n - 1] = n;
			if (p0 > 0 && p0 < n - 1) v2[p0] = query(0, p0);
			else if (!p0) v2[0] = 1;
			AskR(p0 + 1, n - 2);
			if (p0 != n - 1 && v2[n - 1] != v2[n - 2]) ans[n - 1] = v2[n - 2];
			for (int i = 0; i < n; i++) if (ans[i] != -1) buc[ans[i]] = 1;
			for (int i = p0 - 1, now = 0; i >= 0; i--) {
				while (buc[now]) now++;
				ans[i] = now;
				buc[now] = 1;
			}
		}
		// for (int i : ans) cerr << i << " "; cerr << "\n";
		return ans;
	}
	v1[0] = n;
	if (p0 > 0 && p0 < n - 1) v1[p0] = query(p0, n - 1);
	else if (p0 == n - 1) v1[n - 1] = 1;
	AskL(1, p0 - 1);
	if (p0 && v1[0] != v1[1]) ans[0] = v1[1];

	v2[n - 1] = n;
	if (p0 > 0 && p0 < n - 1) v2[p0] = query(0, p0);
	else if (!p0) v2[0] = 1;
	AskR(p0 + 1, n - 2);
	if (p0 != n - 1 && v2[n - 1] != v2[n - 2]) ans[n - 1] = v2[n - 2];
	for (int i = 0; i < n; i++) if (ans[i] != -1) seg[ans[i]].l = seg[ans[i]].r = i;
	// for (int i = 0; i < n; i++) cerr << ans[i] << " \n"[i == n - 1];
	// for (int i = 0; i < n; i++) cerr << v1[i] << " \n"[i == n - 1];
	// for (int i = 0; i < n; i++) cerr << v2[i] << " \n"[i == n - 1];
	for (int i = 1; i < v1[p0]; i++) seg[i].l = max(seg[i].l, p0 + 1);
	for (int i = 1; i < v2[p0]; i++) seg[i].r = min(seg[i].r, p0 - 1);
	for (int i = p0 + 1; i < n; i++) {
		for (int v = v2[i - 1] + 1; v < v2[i]; v++)
			seg[v].r = min(seg[v].r, i);
	}
	for (int i = p0 - 1; i >= 0; i--) {
		for (int v = v1[i + 1] + 1; v < v1[i]; v++)
			seg[v].l = max(seg[v].l, i);
	}
	// cerr << seg[2].l << " " << seg[2].r << "\n";
	sort(seg, seg + n, [](Seg a, Seg b) { return a.r - a.l < b.r - b.l; });
	set<int> s;
	for (int i = 0; i < n; i++) s.emplace(i);
	for (int i = 0; i < n; i++) {
		auto it = s.lower_bound(seg[i].l);
		// assert(*it <= seg[i].r);
		ans[*it] = seg[i].id;
		s.erase(it);
	}
    return ans;
}
