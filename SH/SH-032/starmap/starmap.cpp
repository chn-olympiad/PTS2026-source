#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
int CC,n,k;
void init(int c,int t){
	CC = c;
    return;
}
vector<int>to[510];
int id[510];
int deg[510];
int O[510][510];
int ooo[510];
bool vis[510];
int stk[1000010],tp = 0;
void dfs(int u){
	for(int& i = id[u]; i < (int)to[u].size(); ){
		if(O[u][to[u][i]]){
			i++;
			continue;
		}
		O[u][to[u][i]] ^= 1,O[to[u][i]][u] ^= 1;
		dfs(to[u][i]);
		i++;
	}
	stk[++tp] = u;
}
void OP(int A,int B,int C,int D){
	vector<int>vc;
	int cntt = 0;
	for(int i = 1; i <= n; i++){
		if(i == A || i == B || i == C || i == D) continue;
		cntt++;
		if(cntt > k - 2) break;
		vc.push_back(i);
	}
	vector<int>oo;
	oo.clear();
	for(auto o : vc) oo.push_back(o);
	oo.push_back(A),oo.push_back(B);
	invert(oo);
	oo.clear();
	for(auto o : vc) oo.push_back(o);
	oo.push_back(C),oo.push_back(B);
	invert(oo);
	oo.clear();
	for(auto o : vc) oo.push_back(o);
	oo.push_back(A),oo.push_back(D);
	invert(oo);
	oo.clear();
	for(auto o : vc) oo.push_back(o);
	oo.push_back(C),oo.push_back(D);
	invert(oo);
}
void starmap(int N,int m,int K,int p,vector<int>u,vector<int>v){
	n = N,k = K;
	for(int i = 1; i <= n; i++) to[i].clear(),deg[i] = ooo[i] = vis[i] = 0;
	memset(O,0,sizeof(O));
	for(int i = 1; i <= m; i++){
		deg[u[i - 1]]++,deg[v[i - 1]]++;
		O[u[i - 1]][v[i - 1]] = O[v[i - 1]][u[i - 1]] = 1;
	}
	if(CC >= 5 && CC <= 7){
		int res = n * (n - 1) / 2,tmp = 0;
		vector<int>VCC;
		for(int i = 1; i <= n; i++){
			if((n - 1 + deg[i]) & 1LL) tmp++,VCC.push_back(i);
		}
		tmp /= 2;
		for(int i = 0; i < tmp; i++){
			O[VCC[2 * i]][VCC[2 * i + 1]] ^= 1;
			O[VCC[2 * i + 1]][VCC[2 * i]] ^= 1;
		} 
		res -= tmp;
		report(res);
		tp = 0;
		for(int i = 1; i <= n; i++){
			for(int j = i + 1; j <= n; j++){
				if(!O[i][j]) to[i].push_back(j),to[j].push_back(i);
			}
			id[i] = 0;
		}
		for(int i = 1; i <= n; i++){
			if(vis[i]) continue;
			tp = 0;
			dfs(i);
			tp--;
			for(int j = 1; j <= tp - 2; j++){
				vector<int>tmpp;
				tmpp.push_back(stk[j]),tmpp.push_back(stk[j + 1]),tmpp.push_back(stk[tp]);
				if(stk[j] != stk[j + 1] && stk[j + 1] != stk[tp] && stk[j] != stk[tp]) invert(tmpp);
			}
		}
	}
	if(k == 2){
		report(n * (n - 1) / 2);
		for(int i = 1; i <= n; i++){
			for(int j = i + 1; j <= n; j++){
				if(!O[i][j]){
					vector<int>qq;
					qq.push_back(i),qq.push_back(j);
					invert(qq);
				}
			}
		}
		return;
	}
}
