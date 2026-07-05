#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N = 510;
int C, T;
int e[N][N];
struct tt {
	vector <int> st;
	int val;
	friend bool operator < (tt a, tt b) {
		return a.val > b.val;
	}
};
void init(int c, int t) {
	C = c, T = t;
}
void starmap(int n, int m, int k, int p, vector <int> u, vector <int> v) {
	int now = m;
	for (int i = 0; i < m; i++) e[u[i]][v[i]] = e[v[i]][u[i]] = 1;
	vector <tt> a;
	vector <tt> upd;
	if (1 == 1) {
		for (int i = 0; i < (1ll << n); i++) {
			int cnt = 0;
			for (int j = 1; j <= n; j++) {
				if (i & (1ll << (j - 1))) cnt++;
			}
			if (cnt != k) continue;
			int val = 0;
			vector <int> tmp;
			for (int j = 1; j <= n; j++) {
				if ((i & (1ll << (j - 1))) == 0) continue;
				tmp.push_back(j);
			}
			for (int j = 0; j < tmp.size(); j++) {
				for (int w = j + 1; w < tmp.size(); w++) {
					if (e[tmp[j]][tmp[w]]) val++;
				}
			}
			val = k * (k - 1) / 2 - 2 * val;
			a.push_back(tt{tmp, val});
		}
		for (int P = 1; P <= p; P++) {
			sort(a.begin(), a.end());
			if (a[0].val <= 0) break;
			now += a[0].val;
			upd.push_back(a[0]);
			vector <int> tmp;
			tmp = a[0].st;
			for (int j = 0; j < tmp.size(); j++) {
				for (int w = j + 1; w < tmp.size(); w++) {
					if (e[tmp[j]][tmp[w]] == 1) {
						e[tmp[j]][tmp[w]] = e[tmp[w]][tmp[j]] = 0;
					}else {
						e[tmp[j]][tmp[w]] = e[tmp[w]][tmp[j]] = 1;
					}
				}
			}
			for (int i = 0; i < a.size(); i++) {
				tmp = a[i].st;
				int wc = 0;
				for (int j = 0; j < tmp.size(); j++) {
					for (int w = j + 1; w < tmp.size(); w++) {
						if (e[tmp[j]][tmp[w]] == 1) {
							wc++;
						}
					}
				}
				a[i].val = k * (k - 1) / 2 - 2 * wc;
			}
		}
		report(now);
		for (int i = 0; i < upd.size(); i++) {
			invert(upd[i].st);
		}
	}
}
