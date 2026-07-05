// #include <bits/stdc++.h>
// #include "starmap.h"

// namespace grader {
//     int n, k, p, m, c;
//     struct Bitset {
//         std::vector<uint64_t> b;
//         Bitset(int n) {b.resize((n + 63) >> 6);}
//         void set(int x) {b[x >> 6] |= 1ull << (x & 63);}
//         void reset(int x) {b[x >> 6] &= ~(1ull << (x & 63));}
//         int ask(int x) {return b[x >> 6] >> (x & 63) & 1;}
//         void operator^=(const Bitset &B) {
//             for (size_t i = 0; i < b.size(); i++)
//                 b[i] ^= B.b[i];
//         }
//         int count() {
//             int r = 0;
//             for (size_t i = 0; i < b.size(); i++)
//                 r += __builtin_popcountll(b[i]);
//             return r;
//         }
//     };
//     std::vector<Bitset> B;
//     void ensure(bool expr) {
//         if (!expr) {
//             std::cout << "Invalid operation." << std::endl;
//             exit(0);
//         }
//     }
//     void init() {
//         m = 0;
//         c = -1;
//         B.assign(n, n);
//     }
//     void add(int u, int v) {
//         B[--u].set(--v);
//     }
//     void report(int c) {
//         ensure(grader::c == -1);
//         ensure(0 <= c and c <= n * (n - 1) / 2);
//         grader::c = c;
//     }
//     void invert(const std::vector<int> &s) {
//         ensure(c != -1);
//         ensure(static_cast<int>(s.size()) == k);
//         ensure(m < p);
//         m++;
//         Bitset F(n);
//         for (int i = 0; i < k; i++) {
//             ensure(1 <= s[i] and s[i] <= n and !F.ask(s[i] - 1));
//             F.set(s[i] - 1);
//         }
//         for (int i = 0; i < n; i++)
//             if (F.ask(i)) {
//                 F.reset(i);
//                 B[i] ^= F;
//             }
//     }
//     void output() {
//         int r = 0;
//         for (int i = 0; i < n; i++)
//             r += B[i].count();
//         std::cout << c << ' ' << (r == c) << std::endl;
//     }
// }
// void report(int c) {
//     grader::report(c);
// }
// void invert(std::vector<int> s) {
//     grader::invert(s);
// }

// signed main() {
//     int c, t;
//     std::cin >> c >> t;
//     init(c, t);
//     for (int i = 1; i <= t; i++) {
//         int n, m, k, p;
//         std::cin >> n >> m >> k >> p;
//         grader::n = n;
//         grader::k = k;
//         grader::p = p;
//         std::vector<int> u(m), v(m);
//         grader::init();
//         for (int j = 0; j < m; j++)
//             std::cin >> u[j] >> v[j], grader::add(u[j], v[j]);
//         starmap(n, m, k, p, u, v);
//         grader::output();
//     }
//     return 0;
// }


#include <bitset>
#include <random>
#include <chrono>
#include <cstring>
#include "starmap.h"
#define min(A, B) (A < B ? A : B)
#define max(A, B) (A < B ? B : A)

const int MX = 18 * 18;

void init(int c, int t) {}

inline bool possi(double p, std::mt19937& rand)
{
	return rand() % 10000000 < p * 1e7;
}

void starmap(int n, int m, int k, int p, std::vector <int> u, std::vector <int> v)
{
	std::vector <int> z;
	for (int s = 0; s < 1 << n; s++)
		if (__builtin_popcount(s) == k)
			z.push_back(s);
	std::mt19937 r(std::chrono::steady_clock::now().time_since_epoch().count());
	std::bitset <MX> bs;
	static int id[20][20];
	int te = 0;
	for (int i = 1; i <= n; i++)
		for (int j = i + 1; j <= n; j++)
			id[i][j] = te++;
#define id(u, v) (id[min(u, v)][max(u, v)])
	for (int i = 0; i < m; i++)
		bs.set(id(u[i], v[i]));
	static bool vis[1 << 18];
	memset(vis, 0, sizeof(bool) << n);
	int cnt = m, count = 0;
	for (double t = 1e6; t >= 1e-10; t *= 0.9998)
	{
		int s = z[r() % z.size()];
		int lst = cnt;
		std::vector <int> vv;
		for (int i = 1; i <= n; i++)
			if (s & 1 << i - 1)
				for (int j = i + 1; j <= n; j++)
					if (s & 1 << j - 1)
						cnt += not bs.test(id(i, j)) - bs.test(id(i, j)),
						bs.flip(id(i, j)),
						vv.push_back(id(i, j));
		if ((n <= 8 and not vis[s] and count == p) or cnt <= lst and not possi(exp((cnt - lst) / t), r))
		{
			for (int p : vv)
				bs.flip(p);
			cnt = lst;
		}
		else
			count += not vis[s] - vis[s],
			vis[s] ^= 1;
	}
	report(cnt);
	if (n <= 8)
		for (int s = 0; s < 1 << n; s++)
			if (vis[s])
			{
				std::vector <int> v;
				for (int i = 1; i <= n; i++)
					if (s & 1 << i - 1)
						v.push_back(i);
				invert(v);
			}
}
