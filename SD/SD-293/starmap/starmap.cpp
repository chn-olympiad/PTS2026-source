#include "starmap.h"
#include <iostream>
#include <vector>
using namespace std;
const int MAXN = 510;
int C, T, N, M, P, K;
int cnt = 0, res = 0;
vector<int> finalList;
vector<int> pre;
vector<int> changeList;
int edge[MAXN][MAXN];
vector<int> NumToList(int s) {
	vector<int> list_;
	for(int i = 1; i <= N; i++, s >>= 1)
		if(s & 1) list_.push_back(i);
	return list_;
}
void change(vector<int> list_) {
	int sz = list_.size();
	for(int i = 0; i < sz; i++) {
		for(int j = i + 1; j < sz; j++) {
			int u = list_[i], v = list_[j];
			if(edge[u][v] == 1) cnt--;
			else cnt++;
			edge[u][v] = (edge[u][v] + 1) % 2;
			edge[v][u] = edge[u][v];
		}
	}
}

void dfs(int depth) {
	if(cnt > res) {res = cnt; finalList = changeList;}
	if(depth == P) return;
	for(int s : pre) {
		if(!changeList.empty() && s >= changeList.back()) return;
		changeList.push_back(s);
		vector<int> List_ = NumToList(s);
		change(List_);
		dfs(depth + 1);
		changeList.pop_back(); 
		change(List_);
	}
}
void solve1() {
	changeList.clear();
	for(int s = 0; s < (1 << N); s++) {
		vector<int> List_ = NumToList(s);
		if(List_.size() == K) pre.push_back(s);
	}	
	dfs(1);
	report(res);
	for(int s : finalList) invert(NumToList(s)); 
}
void init(int c, int t) {
	C = c, T = t;
	return;
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
	N = n, M = m, P = p, K = k, res = m, cnt = m;
	finalList.clear();
	for(int i = 1; i <= n; i++)
		for(int j = 1; j <= n; j++)
			edge[i][j] = 0;
	for(int i = 0; i < m; i++)
		edge[u[i]][v[i]] = edge[v[i]][u[i]] = 1;
	if(C >= 0 && C <= 4) solve1();
	return;
}
