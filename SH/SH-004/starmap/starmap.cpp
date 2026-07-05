#include "starmap.h"
#include<iostream>
#include<cstdio>
#include<algorithm>
#include<vector>
#include<cassert>
#define rep(i, a, b) for(int i = (a); i <= (b); i++)
#define per(i, a, b) for(int i = (a); i >= (b); i--)
using namespace std;
const int N = 510;

void init(int c, int t){

}

int deg[N];
bool e[N][N];

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v){
	rep(i, 1, n) deg[i] = 0;
	rep(i, 1, n) rep(j, 1, n) e[i][j] = i != j;
	rep(i, 0, m-1) deg[u[i]]++, deg[v[i]]++, e[u[i]][v[i]] = 0, e[v[i]][u[i]] = 0;
	int tot = n*(n-1)>>1;
	int ans = 0;
	if(k&1){
		vector<int> tmp;
		rep(i, 1, n) if((deg[i]&1) ^ ((n-1)&1)) ans++, tmp.push_back(i);
		assert(!(ans&1));
		ans >>= 1;
		for(int i = 0; i < (int)tmp.size(); i += 2)
			e[tmp[i]][tmp[i+1]] ^= 1, e[tmp[i+1]][tmp[i]] ^= 1;
		if(!((k*(k-1)>>1)&1) && ((tot-m)&1) != (ans&1)){
			int x = 1, y = 1, z = 1;
			if(ans) ans++, x = tmp[0], y = tmp[1];
			else ans = 3; ////
			if(y == x) y++;
			if(z == x) z++;
			if(z == y) z++;
			if(z == x) z++;
			e[x][y] ^= 1, e[y][x] ^= 1, e[x][z] ^= 1, e[z][x] ^= 1, e[y][z] ^= 1, e[z][y] ^= 1;
		}
	}
	else if(!((k*(k-1)>>1)&1) && ((tot-m)&1) != (ans&1)) ans++, e[1][2] ^= 1, e[2][1] ^= 1;
	report(tot-ans);
	if(k == 3){
		rep(i, 2, n) rep(j, i+1, n) if(e[i][j]) invert({1, i, j});
		return;
	}
}
