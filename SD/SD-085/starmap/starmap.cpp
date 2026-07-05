#include "starmap.h"
#include<bits/stdc++.h>
#include<cstdio>
using namespace std; 
const int N = 505; 
bool TaskT = false;
bool g[N][N];
void init(int c, int t) {
	if(c >= 5 && c <= 7)
		TaskT = true;
    return;
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
	memset(g,0,sizeof g);
	for(int i = 0;i < m;i++)
		g[u[i]][v[i]] = g[v[i]][u[i]] = true;
	vector<vector<int> >ans;
	if(TaskT){
		int cnt = 0;
		for(int i = 1;i <= n;i++){
			for(int j = i+1;j <= n;j++){
				if(cnt == p)	break;
				if(g[i][j])	continue;
				for(int r = j+1;r <= n;r++){
					if(cnt == p)break;
					if(g[i][r])	continue;
					if(g[j][r])	m+=2,g[i][j] = g[i][r] = true,g[j][r] = false;
					else	m+=3,g[i][j] = g[i][r] = g[j][r] = true;
					cnt++;
					vector<int> tmp;
					tmp.push_back(i);
					tmp.push_back(j);
					tmp.push_back(r);
					ans.push_back(tmp);
				}
			}
		}
		report(m);
		for(int i = 0;i < cnt;i++){
			invert(ans[i]);
		}
		return;
	}
	report(m);
    return;
}
