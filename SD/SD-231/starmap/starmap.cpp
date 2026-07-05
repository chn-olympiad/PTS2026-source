#include "starmap.h"
#include <bits/stdc++.h>

int curC;
void init(int c, int t) {
	curC = c;
    return;
}

std::set<int> g[568];
int vis[568], curg[568];
void infoUpd(int x, int y) {
	if (g[x].count(y)) {
		g[x].erase(y);
	} else {
		g[x].insert(y);
	}
}

int cnte;
long long infoB[64], infoC[64], ansMsk;
std::vector<int> stB[64], stk;
int curMp[64][64], ansCnt, cntstk;

bool updateB(long long x, int y) {
	long long z = (1ll << y);
	for (int i = cnte - 1; i >= 0; -- i) {
		if ((x >> i) & 1) {
			if (infoB[i] != 0) {
				x ^= infoB[i];
				z ^= infoC[i];
			} else {
				infoB[i] = x;
				infoC[i] = z;
				return true;
			}
		}
	}
	return false;
}

void dfsQwQ(int curi, long long curMsk, long long curOp) {
	if (ansCnt == cnte) {
		return;
	}
	if (curi == cntstk) {
		int cnted = 0;
		for (int i = 0; i < cnte; ++ i) {
			if ((curMsk >> i) & 1) cnted ++;
		}
		if (ansCnt <= cnted) {
			ansCnt = cnted;
			ansMsk = curOp;
		}
	} else {
		dfsQwQ(curi + 1, curMsk, curOp);
		dfsQwQ(curi + 1, curMsk ^ infoB[stk[curi]], curOp ^ infoC[stk[curi]]);
	}
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    	
    if (curC <= 2) {
    	for (int i = 1; i <= n; ++ i) {
    		for (int j = 1; j <= n; ++ j) {
    			curMp[i][j] = 0;
			}
		}
    	cnte = 0;
    	for (int i = 1; i <= n; ++ i) {
    		for (int j = i + 1; j <= n; ++ j) {
    			curMp[i][j] = cnte;
    			curMp[j][i] = cnte;
    			cnte ++;
			}
		}
		for (int i = 0; i < cnte; ++ i) {
			infoB[i] = 0;
			infoC[i] = 0;
		}
		int cntf = 0;
		for (int i = 0; i < (1 << n); ++ i) {
			int cntv = 0;
			for (int j = 0; j < n; ++ j) {
				if ((i >> j) & 1) cntv ++;
			}
			if (cntv != k) {
				continue;
			}
			std::vector<int> curst;
			for (int j = 0; j < n; ++ j) {
				if ((i >> j) & 1) curst.push_back(j + 1);
			}
			long long cur = 0;
			for (auto curu : curst) {
				for (auto curv : curst) {
					if (curu < curv) {
						cur |= (1ll << curMp[curu][curv]);
					}
				}
			}
			if (updateB(cur, cntf)) {
				stB[cntf ++] = curst;
			}
		}
		for (int i = cnte - 1; i >= 0; -- i) {
			for (int j = i - 1; j >= 0; -- j) {
				if ((infoB[i] >> j) & 1) {
					infoB[i] ^= infoB[j];
					infoC[i] ^= infoC[j];
				}
			}
		}
		ansCnt = 0;
		ansMsk = 0;
		cntstk = 0;
		stk.clear();
		for (int i = 0; i < cnte; ++ i) {
			if (infoB[i] != 0) stk.push_back(i);
		}
		cntstk = stk.size();
		
		long long curG = 0;
		for (int i = 0; i < m; ++ i) curG |= (1ll << curMp[u[i]][v[i]]);
		dfsQwQ(0, curG, 0);
		
		report(ansCnt);
		for (int i = 0; i < cntf; ++ i) {
			if ((ansMsk >> i) & 1) {
				invert(stB[i]);
			}
		}
		
		return;
	}
	
	for (int i = 1; i <= n; ++ i) {
		curg[i] = (n + 1) % 2;
	}
	for (int i = 0; i < m; ++ i) {
		curg[u[i]] ^= 1;
		curg[v[i]] ^= 1;
	}
	int ans = n * (n - 1);
	for (int i = 1; i <= n; ++ i) {
		ans -= curg[i];
	}
	ans /= 2;
	report(ans);
	
	for (int i = 1; i <= n; ++ i) {
		g[i].clear();
		vis[i] = 0;
		for (int j = 1; j <= n; ++ j) {
			if (i != j) {
				g[i].insert(j);
			}
		}
	}
	for (int i = 0; i < m; ++ i) {
		infoUpd(u[i], v[i]);
		infoUpd(v[i], u[i]);
	}
	std::queue<int> Q;
	for (int i = 1; i <= n; ++ i) {
		int siz = g[i].size();
		if (siz >= 2 && vis[i] == 0) {
			Q.push(i); vis[i] = 1;
		}
	}
	while (!Q.empty()) {
		int curu = Q.front(); Q.pop(); vis[curu] = 0;
		int siz = g[curu].size();
		if (siz >= 2) {
			int x = *g[curu].begin();
			int y = *g[curu].rbegin();
			std::vector<int> cur;
			cur.push_back(curu);
			cur.push_back(x);
			cur.push_back(y);
			invert(cur);
			
			infoUpd(curu, x); infoUpd(curu, y);
			infoUpd(x, curu); infoUpd(x, y);
			infoUpd(y, curu); infoUpd(y, x);
			
			for (auto i : cur) {
				siz = g[i].size();
				if (siz >= 2 && vis[i] == 0) {
					Q.push(i); vis[i] = 1;
				}
			}
		}
	}
}
