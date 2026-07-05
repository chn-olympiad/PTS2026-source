// GZ-026 贵阳市云城中学 王乾隆 
#include "perm.h"
#include <bits/stdc++.h>
#define X first
#define Y second
#define rep(i, a, b) for (int i = (a); i <= (b); i++)
#define per(i, a, b) for (int i = (a); i >= (b); i--)
#define mp make_pair
#define pb push_back
using namespace std;
typedef long long int ll;
using pii = pair<int, int>;
constexpr int maxn = 2e5 + 10, mod = 998244353;
// QWQ
/*
问若干次 mex，求排列
首先排列的本质不同 mex 区间数量只有 O(n) 个，这个是忘了哪道题有讲

n <= 10，暴力所有 n*(n+1)/2 个区间 
n <= 100
我们先二分出来 0 的位置
得到 0 了之后，考虑向左二分出 1 的位置，如果左边没有就去右
同时得到 01 了之后
接下来有用的区间只会包含 0 和 1
我们以此类推判断 2 在哪边，3 在哪边。。。
但这样是 nlogn 的，能有一些分但不多

二分肯定没有前途，我们这个玩意毕竟是一个线性的

我想半天，好像只能最值分治了吧。。。

0 自然是好求的，问题是知道 0 了之后又咋办。 
我们想办法尽量递归小的那半区间 


现在想办法结合一下部分分

C 性质怎么做

首先我们肯定能知道第一个数的位置

接下来考虑它能影响到的区间，设为 [1, k]，二分出来 

我们考虑用这种方法暴力 [1, B]，这些数很少，我们可以暴力

怎么暴力呢，比如我们取出 1，接下来考虑怎么知道 2
2 要是比 1 大怎么办，我们知道 2 要产生贡献，必须跟 1 在一块，而随机数据下，2 能贡献的区间是很少的（期望 O(1) 个） ，而只要我们能求出有用的区间，它具体是谁我们完全不关心 
我们取前 B 个元素

暴力完之后，此时内层期望下 mex 不会超过 n/B，我们上面一开始的玩意复杂度实际上是 (mex * logn) 的

接下来考虑正解咋做，毕竟这时候我们前面可能都很大，导致内层 mex 没被分割很多 

不是有 B 性质吗，我们考虑从左到右和从右到左都开始做

 
*/
using vec = vector<int>; int Cid, p[maxn], q[maxn]; vec EMP; deque<int> ep;
void init(int c, int t) {
	Cid = c;
} 
vec getans(int n) {
	rep(i, 0, n - 1) q[i] = 0;
	rep(i, 0, n - 1) if (p[i] != -1) q[p[i]] = 1;
	int t = 0;
	rep(i, 0, n - 1) {
		if (p[i] == -1) {
			while (q[t]) ++t; q[t] = 1;
			p[i] = t;
		}
	}
	vec ans;
	rep(i, 0, n - 1) ans.pb(p[i]);
	return ans;
}
vector<int> perm(int n) {
	ep.clear();
	rep(i, 0, n - 1) p[i] = -1, q[i] = 0;
	// 我猜测我可以靠 dp 来求出这个决策 
	if (Cid <= 8 || Cid > 12) {
		// 我实际上可以以 [l, r] 相同的距离二分（假设 [l, r] 包含 0...k-1），来求出 k 到底在哪
		// 这样就是严格 nlogn 的
		int l = 0, r = n - 1;
		while (l < r) {
			int mid = l + r >> 1;
			if (query(l, mid) > 0) r = mid;
			else l = mid + 1;
		} 
		// cout << "qwq:l = " << l << "\n";
		p[l] = 0; int L = l, R = l, k = 1; 
		// 要找 k
		// 这个常数不满，应该还是有些分的 
		// int ct = 0;
		while (k < n) {
			l = 1, r = max(L, n - R);
			while (l < r) {
				int mid = l + r >> 1;
				int ql = max(L - mid, 0), qr = min(R + mid, n - 1);
				if (query(ql, qr) > k) r = mid;
				else l = mid + 1;
			}
			int w = 0;
			int pl = max(L - l, 0), pr = min(R + l, n - 1);
			// cout << "meow:" << pl << " " << R << " " << query(pl, R) << "\n";
			if ((w = query(pl, R)) > k) {
				per(i, L - 1, pl + 1) ep.push_front(i);
				p[pl] = k; int t = k + 1;
				while (t < w && ep.size()) p[ep.front()] = t, ep.pop_front(), ++t;
				k = w; L = pl;
			}
			else {
				rep(i, R + 1, pr - 1) ep.push_back(i);
				w = query(L, pr); 
				p[pr] = k; int t = k + 1;
				while (t < w && ep.size()) p[ep.front()] = t, ep.pop_front(), ++t;
				k = w; R = pr;
			}
			// cout << "L and R : " << L << " " << R << " " << pl << " " << pr << "\n";
			// rep(i, 0, n - 1) cout << p[i] << " "; cout << "\n";
		}
		return getans(n);
	}
	else if (Cid == 9 || Cid == 10) {
		/*
9 1
10
0 9 3 6 2 8 1 5 4 7 
		*/
		p[0] = 0; int k = 1, t = 1; // 往后找 k 
		rep(i, 0, n - 1) {
			// query(0, i) = k 意味着 1...k-1 在 [0, i] 且 k 不在里面
			int w = query(0, i);
			// cout << w << " ";
			if (w > k) {
				p[i] = k; ++k;
				while (w > k) {
					p[t] = k, ++k;
					while (p[t] != -1) ++t;
				}
			}
		}
		// cout << "\n";
		// rep(i, 0, n - 1) cout << p[i] << " ";
		// cout << "\n";
		return getans(n);
	}
	else if (Cid == 11 || Cid == 12) {
		// 先单减后单增
		// 判断最左侧还是最右侧是最值就行
		int l = 0, r = n - 1; int k = n - 1;
		while (l < r) {
			if (query(l + 1, r) == k) p[l] = k, --k, ++l; // 最值在左边 
			else p[r] = k, --k, --r;
		}
		// cout << "done.\n";
		// rep(i, 0, n - 1) cout << p[i] << " ";
		// cout << "\n"; 
		return getans(n);
	}
	return EMP;
}
// g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
/*
int main() {
	// freopen(".in", "r", stdin);
	// freopen(".out", "w", stdout); 
	
	return 0;
}
*/
