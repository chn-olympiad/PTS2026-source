#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

int cc, tt;
void init(int c, int t){
	cc = c;
	tt = t;
	return;
}
vector <int> e[10];
int pp;
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v){
	pp = p;
	for(int i = 0; i < m; i++){
		e[u[i]].push_back(v[i]);
		e[v[i]].push_back(u[i]);
	}
}
