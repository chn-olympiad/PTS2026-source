#include "perm.h"
#include <bits/stdc++.h>

#define rep(i, s, e) for(int i = s; i <= (e); ++i)
#define _rep(i, s, e) for(int i = s; i >= (e); --i)
#define fep(i, s, e) for(int i = s; i < (e); ++i)
#define _fep(i, s, e) for(int i = s; i > (e); --i)

// #define int long long
#define pii pair<int, int>

using namespace std;

constexpr int inf = numeric_limits<int>::max() >> 1;
constexpr int ninf = numeric_limits<int>::min() >> 1;
constexpr int mod = 998244353;
constexpr double eps = 1e-9;

void init(int c, int t) {
    return;
}

int p[30005], low[30005], l, r, mn, cur, cnt;
pii a[30005];
bool vis[30005];

vector<int> perm(int n) {
	fep(i, 0, n) {
		p[i] = n;
		low[i] = 0;
		vis[i] = 0;
	}
	p[0] = query(1, n - 1);
	p[n - 1] = query(0, n - 2);
	vis[p[0]] = vis[p[n - 1]] = 1;
	l = 0, r = n - 1, mn = n;
	while(l + 1 <= r - 1) {
		if(p[l] < p[r]) {
			mn = min(mn, p[r--]);
			cur = query(l, r - 1);
			if(cur < mn) {
				vis[p[r] = cur] = 1;
			}
			else low[r] = mn + 1;
		} else {
			mn = min(mn, p[l++]);
			cur = query(l + 1, r);
			if(cur < mn) {
				vis[p[l] = cur] = 1;
			}
			else low[l] = mn + 1;
		}
	}
	cnt = 0;
	fep(i, 0, n) {
		if(low[i]) {
			a[cnt++] = {low[i], i};
		}
	}
	sort(a, a + cnt, greater<pii>());
	cur = n - 1;
	fep(i, 0, cnt) {
		while(vis[cur--]);
		p[a[i].second] = cur + 1;
	}
	return vector<int>(p, p + n);
}

/*
TeamA$2026SX_Day2*AC~
是祝大家能 AC 至少一道题吗

log
8:38 开题，交互 hyw
8:49 哦是不是并非困难
9:06 写完了
9:12 过小样例了
9:16 调了调过大样例了
9:17 开写拍子
9:25 把拍子挂上了，下一题
9:42 拍了 200,000 组 100 了，拍下 400
10:09 拍了 6,000 组了，先过了
12:50 还是祝大家只能 AC 一道题
*/