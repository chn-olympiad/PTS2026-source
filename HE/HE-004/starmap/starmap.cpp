#include "starmap.h"
#include<bits/stdc++.h>
#define arr array<int , 2>
using namespace std;

int id , T;
void init(int c, int t) {
	id = c; T = t;
    return;
}
const int N = 1010;
bitset<N> e[N];
vector<vector<int> > ans;
void Mov(int x , int y) {
	e[x][y] = (e[x][y] ? 0 : 1);
	e[y][x] = e[x][y];
}
void mov(int x , int y , int z) {
	ans.push_back(vector<int>{x , y , z});
	Mov(x , y); Mov(y , z); Mov(x , z);
}
int tot;
vector<int> f[(int)2e5];
int K , nn;
void dfs(int x , vector<int> tmp) {
	if(nn - x + 1 + (int)tmp.size() < K) return ;
	if((int)tmp.size() == K) {
		f[++ tot] = tmp;
		return ;
	}
	for(int i = x;i <= nn;i ++) {
		tmp.push_back(i);
		dfs(i + 1 , tmp);
		tmp.pop_back();
	}
}
void mmv(int x) {
	ans.push_back(f[x]);
	for(int i = 0;i < K;i ++)
		for(int j = i + 1;j < K;j ++)
			Mov(f[x][i] , f[x][j]);
}
mt19937 rnd(time(0));
int check() {
	int s = 0;
	for(int i = 1;i <= nn;i ++)
		for(int j = i + 1;j <= nn;j ++) s += e[i][j];
	return s;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
//    int L = n * (n - 1) / 2 - m , R = m;
//    int c = k * (k - 1) / 2;
//    L = L % c;
//    cerr << "my : " << n * (n - 1) / 2 << " " << c << " " << L << "\n";
//    L = min(L , c - L);
//    report(n * (n - 1) / 2 - L);
	if(k == 3) {
		ans.clear();
		for(int i = 1;i <= n;i ++)
			for(int j = 1;j <= n;j ++) e[i][j] = 0;
		for(int i = 0;i < m;i ++) e[u[i]][v[i]] = e[v[i]][u[i]] = 1;
		for(int i = 1;i <= n;i ++) e[i][i] = 1;
		for(int i = 1;i <= n;i ++) {
			int tmp = 0;
			for(int j = 1;j <= n;j ++)
				if(!e[i][j]) {
					if(!tmp) tmp = j;
					else mov(i , tmp , j) , tmp = 0;
				}
		}
		int s = 0;
		for(int i = 1;i <= n;i ++)
			for(int j = i + 1;j <= n;j ++) s += e[i][j];
    	report(s);
    	for(auto x : ans) invert(x);
    	return ;
	}
	K = k; nn = n;
	tot = 0; vector<int> opl;
	ans.clear();
	dfs(1 , opl);
//	cerr << tot << "\n";
//	for(int i = 1;i <= tot;i ++) {
//		for(auto x : f[i]) cerr << x << " ";
//		cerr << "\n";
//	}
	for(int i = 1;i <= n;i ++)
		for(int j = 1;j <= n;j ++) e[i][j] = 0;
	for(int i = 0;i < m;i ++) e[u[i]][v[i]] = e[v[i]][u[i]] = 1;
	int tim = 0 , mmx = check();
	for(int op = 1;op <= p;op ++) {
		int ok = 0 , mx = 1e7 , pp = 0;
		for(int i = 1;i <= tot;i ++) {
			int s = 0;
			for(int j = 0;j < k;j ++)
				for(int o = j + 1;o < k;o ++)
					if(e[f[i][j]][f[i][o]]) s ++;
			if(s < k * (k - 1) / 2 - s) {
				ok = 1;
				mmv(i);
				break;
			}
		}
//		if(!ok) mmv(rnd() % tot + 1);
//		if(check() > mmx) mmx = check() , tim = op;
		if(!ok) break;
	}
	int s = 0;
	for(int i = 1;i <= n;i ++)
		for(int j = i + 1;j <= n;j ++) s += e[i][j];
	report(s);
	for(auto x : ans) invert(x);
}
