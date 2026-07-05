#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
#define fir first
#define sec second
#define mk make_pair
#define pii pair<int,int >
const int MX = 505;
int deg[MX],id[20][20],G[20][20];
void init(int c,int t){return;}
void starmap(int n,int m,int k,int p,vector<int > u,vector<int > v){
	for(int i = 1;i <= n;i++)deg[i] = 0;
	for(int i = 0;i < m;i++){deg[u[i]]++;deg[v[i]]++;}
	int num = 0;
	bool flg = false;
	if(k & 1){
		flg = true;
		for(int i = 1;i <= n;i++){
			if(!(deg[i] & 1))flg = false;
			if(((deg[i]) ^ (n - 1)) & 1)num += n - 2;
			else num += n - 1;
		}
		num /= 2;
	}
	else num = n * (n - 1) / 2;
	if((k * (k - 1) / 2) % 2 == 0 && ((num ^ m) & 1)){
		num--;
		if(flg)num -= 2;
	}
	report(num);
	if(n <= 8 && p <= 500){
		for(int i = 0;i < m;i++)G[u[i]][v[i]] = G[v[i]][u[i]] = 1;
		vector<pii > E;
		for(int S = 0;S < 1 << n;S++){
			if(__builtin_popcount(S) == k)E.push_back(mk(S,0));
		}
		int cnt = m;int step = 0;
		while(cnt != num && step < p){
			step++;
			int pos = -1;
			for(int k = 0;k < E.size();k++){
				int S = E[k].fir;vector<int > cur;
				for(int i = 0;i < n;i++)if((S >> i) & 1)cur.push_back(i + 1);
				int edges = 0;
				for(int i = 0;i < cur.size();i++)
					for(int j = i + 1;j < cur.size();j++){edges += G[cur[i]][cur[j]];edges += G[cur[j]][cur[i]];}
				E[k].sec = edges;
				if(pos == -1 || E[k].sec < E[pos].sec)pos = k;
			}
			int S = E[pos].fir;vector<int > cur;
			for(int i = 0;i < n;i++)if((S >> i) & 1)cur.push_back(i + 1);
			invert(cur);
			for(int i = 0;i < cur.size();i++)
				for(int j = i + 1;j < cur.size();j++){G[cur[i]][cur[j]] ^= 1;G[cur[j]][cur[i]] ^= 1;}
			cnt = 0;
			for(int i = 1;i <= n;i++)
				for(int j = i + 1;j <= n;j++)if(G[i][j])cnt++;
		}
		for(int i = 1;i <= n;i++)
			for(int j = 1;j <= n;j++)G[i][j] = 0;
	}
}