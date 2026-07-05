#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

const int N = 3e4 + 5;

void init(int c, int t) {
	
}

int in[N], rin[N], inb, onei[N], oneib;

struct minmex {
	int l, r, val;
} mm[N];
int mmd;

bool vis[N];

std::vector<int> perm(int n) {
	
	for (int i = 0; i <= n; i ++) vis[i] = false;
	mmd = 0;
	inb = 0;
	for (int i = 1; i <= n; i ++) in[i] = onei[i] = 0;
	
	in[1] = onei[n] = n;
	for (int i = 2; i <= n; i ++) {
		int now = query(i - 1, n - 1);
		if (now == 0) {
			inb = i - 1; break;
		}
		in[i] = now;
	}
	if (inb == 0) inb = n;
	for (int i = 1; i <= n; i ++) rin[i] = in[n - i + 1];
	
	oneib = inb;
	for (int i = n - 1; i >= oneib; i --) {
		onei[i] = query(1 - 1, i - 1);
	}
	
	for (int i = 1; i <= inb; i ++) {
		if (in[i] != in[i - 1]) {
			int l = lower_bound(rin + 1, rin + n + 1, in[i]) - rin - 1;
			l = n - l;
			int r = lower_bound(onei + 1, onei + n + 1, in[i]) - onei;
			mm[++ mmd] = (minmex){l, r, in[i]};
		}
	}
	
	for (int i = n - 1; i >= oneib; i --) {
		if (onei[i] != onei[i + 1]) {
			int l = lower_bound(rin + 1, rin + n + 1, onei[i]) - rin - 1;
			l = n - l;
			int r = lower_bound(onei + 1, onei + n + 1, onei[i]) - onei;
			mm[++ mmd] = (minmex){l, r, onei[i]};
		}
	}
	
	sort(mm + 1, mm + mmd + 1, [](minmex i, minmex j) {
		return i.val < j.val;
	});
	
	vector<int> ans(n, 0);
	
	for (int i = 2; i <= mmd; i ++) {
		if (mm[i].l != mm[i - 1].l) {
			ans[mm[i].l - 1] = mm[i - 1].val;
		} else {
			ans[mm[i].r - 1] = mm[i - 1].val;
		}
		vis[mm[i - 1].val] = true;
	}
	
	int now = n - 1;
	for (int i = mmd; i > 1; i --) {
		if (mm[i].l != mm[i - 1].l) {
			for (int j = mm[i].l; j < mm[i - 1].l; j ++) if (!ans[j - 1]) {
				while (vis[now]) now --;
				ans[j - 1] = now --;
			}
		} else {
			for (int j = mm[i].r; j > mm[i - 1].r; j --) if (!ans[j - 1]) {
				while (vis[now]) now --;
				ans[j - 1] = now --;
			}
		}
	}
	
	return ans;
}