/*
 * 题意：至多进行 p 次如下操作：选择图中的 k 个点，反转它们之间的连边状态。最后使得整个
 * 图中的边数最多。
 * */

#include <bits/stdc++.h>
#include "starmap.h"
typedef long long ll;
const int INF = 0x3f3f3f3f, _INF = 0xc0c0c0c0;
const ll LLINF = 0x3f3f3f3f3f3f3f3f, _LLINF = 0xc0c0c0c0c0c0c0c0;

const int N = 5e2+10;

bool g[N][N];

std::vector<std::vector<int> > ans;
std::vector<std::vector<int> > curr;
int maxEdgeCnt;

std::vector<int> choise;
bool chosen[N]; bool tmpChosen[N];
int _k, _m, _p, _n;

double getTime() {
	return 1.0 * clock() / CLOCKS_PER_SEC;
}

void dfs(int cnt, int actCnt) {
	//std::cerr << cnt << ' ' << actCnt << '\n';
	if (cnt == _k) {
		curr.push_back(choise);
		int edgeCnt = _m;
		for (int i = 0; i < int(choise.size()); i++) {
			for (int j = i + 1; j < int(choise.size()); j++) {
				int u = choise[i], v = choise[j];
				if (g[u][v]) edgeCnt--;
				else edgeCnt++;
				g[u][v] = !g[u][v];
			}
		}
		if (edgeCnt > maxEdgeCnt) {
			ans = curr;
			maxEdgeCnt = edgeCnt;
		}
		if (actCnt < _p && getTime() < 5.5) {
			for (int i = 1; i <= _n; i++) {
				tmpChosen[i] = chosen[i];
				chosen[i] = false;
			}
			std::vector<int> tmpChoise = choise;
			choise.clear();
			dfs(0, actCnt + 1);
			choise = tmpChoise;
			for (int i = 1; i <= _n; i++) {
				chosen[i] = tmpChosen[i];
			}
		}
		for (int i = 0; i < int(choise.size()); i++) {
			for (int j = i + 1; j < int(choise.size()); j++) {
				g[choise[i]][choise[j]] = !g[choise[i]][choise[j]];
			}
		}
		curr.pop_back();
		return;
	}
	for (int i = 1; i <= _n; i++) {
		if (!chosen[i]) {
			chosen[i] = true;
			choise.push_back(i);
			dfs(cnt + 1, actCnt);
			chosen[i] = false;
			choise.pop_back();
		}
	}
}

void init(int c, int t) {}

void starmap(int n, int m, int k, int p, std::vector<int> u,
std::vector<int> v) {
	//std::cerr << "ok\n";
	_k = k; _m = m; _p = p; _n = n;
	ans.clear(); curr.clear();
  for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) g[i][j] = false;
	}
	for (int i = 0; i < m; i++) {
		g[u[i]][v[i]] = true;
	}
	dfs(0, 0);
	report(maxEdgeCnt);
	for (auto const &i : ans) invert(i);
}

/*
 * Obviously, I have no energy to gain more points. I spent 4.5 hours
 * and got 20pts, which is just rubbish.
 * 
 * So I want to write something to send me to the Exhibition of
 * Confusing Behaviours.
 * 
 * My "vegetableness" may be partly because I started my journey of OI
 * on 24 June 2025, which is only about 8.5 months from now. To be honest,
 * the experience was tough, and it was not so easy for me to step onto
 * the stage of the provincial team selection.
 * 
 * I must say that the two days taught me that the way for me is really
 * long, and the ocean of OI knowledge is wide. Expectation, bitset,
 * interactive problems... Countless treasures are hidden behind the
 * tough doors, but I'm just hitting the doors with only force, not the
 * right key, which can only be gotten with hard work and deep thinking.
 * 
 * Now, I want to say thanks to the people who helped me to walk further
 * on the difficult road, including my parents, teachers and friendly 
 * classmates, who lighten me in the dark.
 * 
 * I love an idiom very much: "20 years later, what you will be regret 
 * for is what you didn't do, but not what you did", which is just a
 * perfect outline of my choice.
 * 
 * I firmly believe that this failure is just a pause, not the end. See
 * you again this Semptember, CCF!
 * */
