#include <bits/stdc++.h>
#include "starmap.h"
#define rep(i,a,b) for (int i = a; i <= b; ++ i)
#define per(i,a,b) for (int i = a; i >= b; -- i)
#define ll long long
#define INF 0x3f3f3f3f
#define llINF 0x3f3f3f3f3f3f3f3fLL

using namespace std;

vector<int> e[510];

void init(int tid, int t) {
	
}

void starmap(int n, int m, int k, int p, vector<int> uv, vector<int> vv) {
	rep (i,1,n) vector<int>().swap(e[i]);
	rep (i,0,m - 1) e[uv[i]].emplace_back(vv[i]), e[vv[i]].emplace_back(uv[i]);
	
	/*
	别回来，别回来
	我将终究顺流入大海
	顺流入大海
	海不问我从何处来
	长风长风飘在山海间
	白鸟白鸟展翅入苍天
	一去入苍天
	苍天远在海对面
	一去入苍天
	苍天远比海更远 
	*/
}