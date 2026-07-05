#include "perm.h"
#include <bits/stdc++.h>

#define fir first
#define sec second

#define L(i, j, k) for (int i = (j); i <= (k); ++i)
#define R(i, j, k) for (int i = (j); i >= (k); --i)

#define mkp make_pair
#define epb emplace_back
#define All(a) begin(a), end(a)
#define mem(a, x) memset(a, x, sizeof(a))
#define sz(a) (int)(a.size())

using namespace std;

using ui = unsigned int;
using ll = long long;
using ull = unsigned long long;
using lll = __int128;
using ulll = unsigned __int128;

template<typename T>
void chkmin(T &x, T y) {
	if (x > y) x = y;
}
template<typename T>
void chkmax(T &x, T y) {
	if (x < y) x = y;
}

void init(int c, int t) {
	
}

const int kN = (int)3e4 + 10;

int pre_mn[kN], suf_mn[kN];
bool used[kN];

vector<int> perm(int n) {
	vector<int> ans(n, n);
	fill(pre_mn, pre_mn + n + 1, 0);
	fill(suf_mn, suf_mn + n + 1, 0);
	int pos0 = n - 1;
	L(i, 0, n - 2) {
		pre_mn[i] = query(i + 1, n - 1);
		if (!pre_mn[i]) {
			pos0 = i;
			break;
		}
	}
	L(i, pos0 + 1, n - 1) {
		suf_mn[i] = query(0, i - 1);
	}
	suf_mn[0] = 0;
	mem(used, 0);
	L(i, 0, n - 1) {
		if (!i || pre_mn[i] < pre_mn[i - 1]) {
			ans[i] = pre_mn[i];
			used[ans[i]] = true;
		}
	}
	L(i, 0, n - 1) {
		if (i == n - 1 || suf_mn[i] < suf_mn[i + 1]) {
			ans[i] = suf_mn[i];
			used[ans[i]] = true;
		}
	}
	vector<int> pos, val;
	L(i, 0, n - 1) {
		if (ans[i] == n) pos.epb(i);
		if (!used[i]) val.epb(i);
	}
	sort(All(pos), [&](const auto &a, const auto &b) {
		return max(pre_mn[a], suf_mn[a]) > max(pre_mn[b], suf_mn[b]);
	});
	sort(All(val), greater<>());
	L(i, 0, sz(pos) - 1) {
		ans[pos[i]] = val[i];
	}
	return ans;
}
