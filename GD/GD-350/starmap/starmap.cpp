#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
#define rep(i, l, r) for(int i = l; i <= r; i++)
#define per(i, l, r) for(int i = l; i >= r; i--)
#define fpf(...) fprintf(stderr, __VA_ARGS__)

#include "starmap.h"

int n, m, k, p;
int g[505][505];

//void report(int c){
//	cout << c << '\n';
//}
//void invert(vector<int> s){
//	for(int u : s) cout << u << ' ';
//	cout << '\n';
//}

int c, t;
void init(int C, int T){
	c = C, t = T;
}

vector<int> tmp;
vector<vector<int>> res, ans;
void dfs(int i, int cnt){
	if(i == n + 1){
		if(cnt == k) res.push_back(tmp);
		return;
	}
	tmp.push_back(i);
	dfs(i + 1, cnt + 1);
	tmp.pop_back();
	dfs(i + 1, cnt);
}
void starmap(int N, int M, int K, int P, vector<int> U, vector<int> V){
	n = N, m = M, k = K, p = P;
	
	if(c >= 8){
		int res = n * (n - 1) / 2;
		report(res - (m % 2 != res % 2));
		return;
	}
	
	tmp.clear(), res.clear(), ans.clear();
	
	rep(u, 1, n) rep(v, 1, n) g[u][v] = 0;
	
	rep(i, 0, (int)U.size() - 1){
		g[U[i]][V[i]] = g[V[i]][U[i]] = 1;
	}
	
	dfs(1, 0);
	
	int tot_score = 0;
	while(1){
		if(ans.size() >= p) break;
		bool flg = 0;
		for(vector<int> &tmp : res){
			
//			for(int u : tmp) fpf("u: %d \n", u);
			
			int node = tmp.size();
			int cnt = 0;
			for(int u : tmp){
				for(int v : tmp){
					if(u == v) continue;
//					fpf("u: %d, v: %d, g[u][v]: %d\n", u, v, g[u][v]);
					cnt += g[u][v];
				}
			}
			int score = node * (node - 1) / 2 - cnt;
			
//			fpf("cnt = %d, score = %d\n", cnt, score);
			
			if(score > 0){
				tot_score += score;
				flg = 1;
				for(int u : tmp){
					for(int v : tmp){
						if(u == v) continue;
						g[u][v] = 1 - g[u][v];
					}
				}
				ans.push_back(tmp);
			}
//			fpf("\n------\n");
		}
		if(!flg) break;
	}
	
	report(m + tot_score);
	for(vector<int> &tmp : ans){
		invert(tmp);
	}
}
//signed main(){
//	int C = read(), T = read();
//	init(C, T);
//	while(T--){
//		int N = read(), M = read(), K = read(), P = read();
//		vector<int> U, V;
//		rep(i, 1, M){
//			int u = read(), v = read();
////			fpf("u: %d, v: %d\n", u, v);
//			U.push_back(u), V.push_back(v);
//		}
//		starmap(N, M, K, P, U, V);
//	}
//	return 0;
//}
