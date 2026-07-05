#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c, int t) {
	return ;
}
const int N = 505;
set <int > s[N];
set <pair <int, int> > dam;
vector <int > stk[N * N]; int top;
vector <int > tmp;
bool fl[1 << 18];
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	top = 0;
	int res = m;
	for (int i = 1; i <= n; ++ i)
		for (int j = 1; j <= n; ++ j) if (i != j) s[i].insert(j);
	for (int i = 0; i < m; ++ i) s[u[i]].erase(v[i]), s[v[i]].erase(u[i]);
	if (k == 3) {
		for (int i = 1; i <= n; ++ i) {
			while (s[i].size() > 1) {
				int u = *s[i].begin(); s[i].erase(s[i].begin());
				int v = *s[i].begin(); s[i].erase(s[i].begin());
				s[u].erase(i), s[v].erase(i);
				res += 2;
				auto it = s[u].lower_bound(v);
				if (it != s[u].end() && (*it) == v) s[u].erase(v), s[v].erase(u), res ++;
				else s[u].insert(v), s[v].insert(u), res --;
				++ top;
				stk[top].resize(3);
				stk[top][0] = i, stk[top][1] = u, stk[top][2] = v;
			}
		}
		report(res);
		for (int i = 1; i <= top; ++ i) invert(stk[i]);
	} else if (n <= 18) {
		for (int S = (1 << n) - 1; S; -- S) {
			int cnt = 0;
			for (int i = 0; i < n; ++ i) cnt += ((S >> i) & 1);
			if (cnt == k) fl[S] = 0, tmp.emplace_back(S); else continue;
			// cerr << S << '\n';
			cnt = 0;
			for (int i = 0; i < n; ++ i) if ((S >> i) & 1) {
				for (int j = i + 1; j < n; ++ j) if ((S >> j) & 1) {
					auto it = s[i + 1].lower_bound(j + 1);
					if (it != s[i + 1].end() && (*it) == j + 1) cnt ++;
				}
			}
			dam.insert(make_pair(-cnt, S));
		}
		int siz = k * (k - 1) >> 1;
		while (1) {
			auto it = dam.begin();
			int cnt = -(*it).first;
			// cerr << res << ' ' << cnt << ' ' << siz << '\n';
			if (cnt > (siz - cnt)) {
				res += cnt; res -= siz - cnt;
				int S = (*it).second; // fl[S] = 1;
				dam.clear(); ++ top; stk[top].resize(k);
				cnt = 0;
				for (int i = 0; i < n; ++ i) if ((S >> i) & 1) stk[top][cnt ++] = i + 1;
				for (int i = 0; i < n; ++ i) if ((S >> i) & 1) {
					for (int j = 0; j < n; ++ j) if ((i != j) && ((S >> j) & 1)) {
						auto it = s[i + 1].lower_bound(j + 1);
						if (it != s[i + 1].end() && (*it) == j + 1) s[i + 1].erase(j + 1);
						else s[i + 1].insert(j + 1);
					}
				}
				for (auto S : tmp) if (!fl[S]) {
					// cerr << S << '\n';
					cnt = 0;
					for (int i = 0; i < n; ++ i) if ((S >> i) & 1) {
						for (int j = i + 1; j < n; ++ j) if ((S >> j) & 1) {
							auto it = s[i + 1].lower_bound(j + 1);
							if (it != s[i + 1].end() && (*it) == j + 1) cnt ++;
						}
					}
					dam.insert(make_pair(-cnt, S));
				}
			} else break;
		}
		dam.clear();
		vector <int>().swap(tmp);
		report(res);
		for (int i = 1; i <= top; ++ i) invert(stk[i]);
	} // else 
	for (int i = 1; i <= n; ++ i) s[i].clear();
}
