#include"starmap.h"
#include<bits/stdc++.h>
#define R(x) memset(x , 0 , sizeof(x))
#define P push_back
#define C(x , y) mp[x][y] ^= 1 , mp[y][x] ^= 1
using namespace std;

const int M = 510;
int C , T , mp[M][M];
void init(int c , int t){ C = c , T = t; }

vector<int> a0 , a1 , a2;
int st[M] , sz , ans;
void starmap(int n , int m , int k , int p , 
vector<int> u , vector<int> v){
	memset(mp , 0 , sizeof(mp)) , ans = 0 , a0.clear() , a1.clear() , a2.clear();
	for(int i = 0; i < m; ++i) mp[u[i]][v[i]] = mp[v[i]][u[i]] = 1;
	while(1){
		bool ch = 0;
		for(int i = 1; i <= n; ++i){
			sz = 0;
			for(int j = 1; j <= n; ++j)
				if(i != j && !mp[i][j]) st[++sz] = j;
			for(int j = 1; j <= sz / 2; ++j){
				int u = st[2 * j - 1] , v = st[2 * j];
				ch = 1 , a0.P(i) , a1.P(u) , a2.P(v);
				C(i , u) , C(i , v) , C(u , v);
			}
		}
		if(!ch) break;
	}
	for(int i = 1; i <= n; ++i)
		for(int j = i + 1; j <= n; ++j)
			ans += mp[i][j];
	report(ans);
	int cnt = a0.size();
	for(int i = 0; i < min(cnt , p); ++i){
		vector<int> cur = {a0[i] , a1[i] , a2[i]};
		invert(cur);
	}
}