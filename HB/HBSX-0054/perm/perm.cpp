// #include <bits/stdc++.h>
// #include "perm.h"
// int pre[30010], suf[30010];
// namespace grader {
//     int n, m;
//     std::vector<int> p;
//     int ask(std::vector<int> w) {
//         std::vector<int> s(n);
//         for (int x: w) s[x] = 1;
//         for (int i = 0; i < n; i++)
//             if (!s[i])
//                 return i;
//         return n;
//     }
//     int query(int l, int r) {
//         if (l < 0 or r > n - 1 or l > r) {
//             std::cout << "Invalid operation." << std::endl;
//             exit(0);
//         }
//         m++;
// 		return l == 0 ? suf[r + 1] : pre[l - 1];
//         return ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
//     }
// }
// int query (int l, int r) {
//     return grader::query(l, r);
// }

// signed main() {
// 	std::ios::sync_with_stdio(false);
// 	std::cin.tie(0);
// 	std::cout.tie(0);
// 	freopen("perm.in", "r", stdin);
// 	freopen("perm.out", "w", stdout);
//     int c, t, m = 0;
//     std::cin >> c >> t;
//     init(c, t);
//     for (int i = 1; i <= t; i++) {
//         int n;
//         std::cin >> n;
//         std::vector<int> p(n);
//         for (int j = 0; j < n; j++) std::cin >> p[j];
// 		pre[0] = p[0];
// 		for (int i = 0; i < n - 1; i++)
// 			pre[i + 1] = std::min(pre[i], p[i + 1]);
// 		suf[n - 1] = p[n - 1];
// 		for (int i = n - 2; ~i; i--)
// 			suf[i] = std::min(suf[i + 1], p[i]);
//         grader::n = n;
//         grader::m = 0;
//         grader::p = p;
//         auto q = perm(n);
//         if (static_cast<int>(q.size()) != n) {
//             std::cout << "Invalid operation." << std::endl;
//             return 1;
//         }
//         std::vector<int> f(n);
//         for (int j = 0; j < n; j++) {
//             if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
//                 std::cout << "Wrong answer." << std::endl;
//                 return 1;
//             }
//             f[q[j]] = 1;
//         }
// 		for (int i = 0, mn = n, mnq = n; i < n; i++)
// 			if ((mn = std::min(mn, p[i])) != (mnq = std::min(mnq, q[i])))
// 				return 1;
// 		for (int i = n - 1, mn = n, mnq = n; i; i--)
// 			if ((mn = std::min(mn, p[i])) != (mnq = std::min(mnq, q[i])))
// 				return 1;
//         m = std::max(m, grader::m);
//     }
//     std::cout << "Correct.\n" << m << std::endl;
//     return 0;
// }


#include "perm.h"

void init(int c, int t) {}

std::vector <int> perm(int n)
{
	std::vector <int> p(n);
	int mid;
	for (mid = 0; mid < n and (p[mid] = (mid < n - 1 ? query(mid + 1, n - 1) : 0)); mid++);
	for (int i = n - 1; i > mid; i--)
		p[i] = query(0, i - 1);

	std::vector <bool> vis(n);
	for (int i = 0; i < n; i++)
		vis[p[i]] = true;
	std::vector <std::pair <int, int> > seg(n);
	for (int i = 0; i < mid; )
	{
		seg[p[i]].first = i + 1;
		for (int l = i; i < mid and p[i] == p[l]; i++)
			seg[p[l]].second = i;
	}
	for (int i = n - 1; i > mid; )
	{
		seg[p[i]].second = i - 1;
		for (int r = i; i > mid and p[i] == p[r]; i--)
			seg[p[r]].first = i;
	}
	for (int i = n - 1, j = n - 1; i; i--)
		if (vis[i])
		{
			auto it = p.begin() + seg[i].first;
			for (; it != next(p.begin() + seg[i].second); it++)
			{
				for (; vis[j]; j--);
				*it = j--;
			}
		}
	return p;
}