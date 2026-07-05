#include "starmap.h"

void init(int c,int t){
	return;
}

int nk,kk;
std::vector<int> vec;
bool vs[15];
bool g[15][15];
int mk;
std::vector<std::vector<int> > ans;

void dfs(int x,int q){
	if(x >= kk){
		int sum1 = 0,sum0 = 0;
		for(int i = 0;i < kk;++ i){
			for(int j = i+1;j < kk;++ j){
				if(g[vec[i]][vec[j]] == 1) sum1++;
				else sum0++;
			}
		}
		if(sum1 > sum0) return;
		for(int i = 0;i < kk;++ i){
			for(int j = i+1;j < kk;++ j){
				int ttoo = g[vec[i]][vec[j]]^1;
				g[vec[i]][vec[j]] = ttoo;
				g[vec[j]][vec[i]] = ttoo;
			}
		}
		mk -= sum1;mk += sum0;
		ans.push_back(vec);
		return;
	}
	for(int i = q+1;i <= nk;++ i){
		if(vs[i]) continue;
		vec.push_back(i);
		vs[i] = 1;
		dfs(x+1,i);
		vs[i] = 0;
		vec.pop_back();
	}
}

void starmap(int n,int m,int k,int p,
	std::vector<int> u,std::vector<int> v){
	if(n > 8){
		report(m);
		std::vector<int> a;
		for(int i = 1;i <= k;++ i)
			a.push_back(i);
	    if(p != 0) invert(a);
	    return;
	}
	nk = n;kk = k;mk = m;
	for(int i = 0;i < u.size();++ i)
		g[u[i]][v[i]] = g[v[i]][u[i]] = 1;
	dfs(0,0);
	report(mk);
	int mxans = ans.size();
	if(p < mxans) mxans = p;
	for(int i = 0;i < mxans;++ i)
		invert(ans[i]);
	return;
}
//星图铺就的，未必是归途。
//但有人循着它，便不算迷路。
//？？？
//rand()pts(???8pts如果这样能过编的话 
