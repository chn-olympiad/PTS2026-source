#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

const int N = 500, S = 5e5;

int cid, ans;

void init(int c, int t)
{
	cid = c;
	return ;
}

//bitset<N+5> mat[N+5];
bool mat[N+5][N+5];

unordered_set<int> fst[N+5];

pair<int, pair<int, int>> op[S+5];
int siz;

int oper[S+5];

void valid(int x)
{
	vector<int> tmp;
	for (int v = x, b = 1; v; v >>= 1, b++) if (v & 1) tmp.push_back(b);

	int one = 0, zero = 0;

	for (int i = 0; i < tmp.size(); i++) {
		for (int j = i + 1; j < tmp.size(); j++) {
			if (mat[tmp[i]][tmp[j]]) one++;
			else zero++;
		}
	}

	if (zero - one > 0) {
		ans += zero - one;
		for (auto u : tmp) for (auto v : tmp) if (u != v) mat[u][v] ^= 1;
		oper[++siz] = x;
	}
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v)
{
	for (int i = 1; i <= n; i++) {
//		mat[i].set();
//		mat[i].reset(i);
		for (int j = 1; j <= n; j++) if (i != j) mat[i][j] = 1;
	}

	for (int i = 0; i < m; i++) mat[u[i]][v[i]] = mat[v[i]][u[i]] = 0;

	ans = m;

	if (k == 2) {
		ans = min(n * (n - 1) / 2, m + p);
		//printf("ans=%d\n", ans);

		report(ans);
		int tim = p;
		for (int i = 1; i <= n && tim; i++) {
			for (int j = i + 1; j <= n && tim; j++) {
				if (mat[i][j]) {
					invert(vector<int> {i, j});
					tim--;
				}
			}
		}
		return ;
	}

	if (1 <= cid && cid <= 4 && k != 3) {
		siz = 0;
		for (int i = (1 << k) - 1; i < (1 << n); ) {
			valid(i);
			int lb = i & -i;
			i = (i + lb) | ( ((i + lb) ^ i) / lb >> 2 );
		}
		report(ans);
		vector<int> tmp;
		for (int i = 1; i <= siz && i <= p; i++) {
			tmp.clear();
			for (int x = oper[i], b = 1; x; x >>= 1, b++) if (x & 1) tmp.push_back(b);
			//printf("tmp.size()= %d\n", tmp.size());
			invert(tmp);
		}
		return ;
	}

	for (int i = 1; i <= n; i++) {
		fst[i].clear();
		for (int j = 1; j <= n; j++) if (mat[i][j]) fst[i].insert(j);
	}

	siz = 0;
	bool flag = 1;
	while (flag) {
		flag = 0;
		
	//	int recu, recv, recx;

		for (int u = 1; u <= n && !flag; u++) {
			for (auto v : fst[u]) {
				for (auto x : fst[v]) {
					if (x != u) {
						mat[u][v] = mat[v][u] = 0;
						mat[v][x] = mat[x][v] = 0;

						if (mat[x][u]) ans += 3;
						else ans++;
						
						mat[u][x] = !mat[u][x];
						mat[x][u] = !mat[x][u];

						flag = 1;

						fst[u].erase(v);
						fst[v].erase(u);

						fst[x].erase(v);
						fst[v].erase(x);

						if (mat[u][x]) fst[x].insert(u), fst[u].insert(x);
						else fst[u].erase(x), fst[x].erase(u);

						op[++siz] = make_pair(u, make_pair(v, x));
						break;
					}
				}
				if (flag) break;
			}
		}

//		if (flag) {
//			fst[recu].erase(recv);
//			fst[recv].erase(recu);
//
//			fst[recx].erase(recv);
//			fst[recv].erase(recx);
//
//			if (mat[recu][recx]) fst[recx].insert(recu), fst[recu].insert(recx);
//			else fst[recu].erase(recx), fst[recx].erase(recu);
//		}

	//	for (int i = 1; i <= n; i++) {
	//		for (int j = 1; j <= n; j++) printf("%d ", mat[i][j]);
	//		puts("");
	//	}
	//	printf("ans=%d\n", ans);
	//	puts("---");
	}

	//printf("ans=%d\n", ans);

	report(ans);
	for (int i = 1; i <= siz && i <= p; i++) {
		invert(vector<int> {op[i].first, op[i].second.first, op[i].second.second});
	}
}

