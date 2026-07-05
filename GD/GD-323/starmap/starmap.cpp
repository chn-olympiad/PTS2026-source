#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
int rp = 114514;
#define GDOI rp+=
int C;
void init(int c,int t){
	C = c;
	GDOI 2026;
	rp++;
	return ;
}

int ans = 0;
vector <int> res,ansr;
bool g[505][505];
void dfs(int cur,int lst,int n,int k,int sum){
	if (cur > k){
		if (sum > ans){
			ans = sum;
			ansr = res;
		}
		return ;
	}
	if (n - (lst + 1) + 1 < k - cur + 1){
		return ;
	}
	for (int i = lst + 1;i <= n;i++){
		for (int j = 0;j < cur - 1;j++){
			int now = res[j];
			sum += (g[i][now]?-1:1);
			g[i][now] = !g[i][now];
			g[now][i] = !g[now][i];
		}
		res.push_back(i);
		dfs(cur + 1,i,n,k,sum);
		res.pop_back();
		for (int j = 0;j < cur - 1;j++){
			int now = res[j];
			sum += (g[i][now]?-1:1);
			g[i][now] = !g[i][now];
			g[now][i] = !g[now][i];
		}
	}
}

vector <int> qwq[124755];
void starmap(int n,int m,int k,int p,vector <int> u,vector <int> v){
	for (int i = 1;i <= n;i++){
		for (int j = 1;j <= n;j++){
			g[i][j] = false;
		}
	}
	for (int i = 0;i < m;i++){
		g[u[i]][v[i]] = g[v[i]][u[i]] = true;
	}
	int cnt = m,opt = 0;
	for (int i = 1;i <= p;i++){
		ans = 0;
		dfs(1,0,n,k,0);
		if (ans == 0){
			break;
		}
		qwq[i] = ansr;
		cnt += ans;
		for (int j = 0;j < k;j++){
			for (int l = j + 1;l < k;l++){
				int u = ansr[j],v = ansr[l];
				g[u][v] = !g[u][v];
				g[v][u] = !g[v][u];
			}
		}
		opt++;
	}
	report(cnt);
	for (int i = 1;i <= opt;i++){
		invert(qwq[i]);
	}
	return ;
}
