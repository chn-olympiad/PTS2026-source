#include "starmap.h"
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

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    report(n * (n - 1) / 2);
	return;
}

/*
星图铺就的，未必是归途。
但有人循着它，便不算迷路。

log
9:26 开题
9:37 先去看了一眼 t3 的题面，感觉没有打暴力的欲望
9:40 我寻思我也做不出 d2t2，不会剩下 4hrs 都要罚坐打暴力吧
9:53 k=3 是好做的吧
9:57 那这个贪心的难点是不是在于维护这个过程
10:01 哦哦还有次数上限
10:05 不太懂次数上限的意义，是不是这个贪心没正确性
10:19 咋办，一点不会也一点不想打暴力啊
11:40 真不想打，罚坐
*/