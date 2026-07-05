#include<bits/stdc++.h>
#include "starmap.h"
#define lowbit(x) x & (-x)
#define fi first
#define se second
using namespace std;
typedef long long ll;
const int N = 505;
void init(int c, int t){
	
}
const int eps = 15;
mt19937 R(time(0));
int n, m, k, p;
bitset<N> f[N];
void starmap(int _n, int _m, int _k, int _p, std::vector<int> _u,
std::vector<int> _v){
	n = _n, m = _m, k = _k, p = _p;
	for(int i = 1; i <= n; ++i)
	  f[i].reset();
	for(int u, v, i = 0; i < m; ++i){
		u = _u[i], v = _v[i];
		f[u][v] = f[v][u] = 1;
	}
	vector<vector<int>> all;
	int tim = 0;
	while(p && (++tim) <= 1e4){
		int u = 0, mn = 1e9;
		for(int i = 1; i <= n; ++i){
			if((int)f[i].count() < mn){
				mn = f[i].count();
				u = i;
			}
		}
		bitset<N> V;
		V[u] = 1;
		for(int i = 1; i < k; ++i){
			if(R() % 10 == 1){
				int u = R() % n + 1;
				while(V[u])
				  u = R() % n + 1;
				V[u] = 1;
			}
			else{
				int mn = 1e9, id = 0;
				for(int x = 1; x <= n; ++x){
					if(V[x])
					  continue;
					int num = (f[x] & V).count();
					if(num < mn){
						mn = num;
						id = x;
					}
				}
				V[id] = 1;
			}
		}
		vector<int> s;
		for(int i = 1; i <= n; ++i)
		  if(V[i])
		    s.push_back(i);
		int num = 0;
		for(auto v : s)
		  num += (f[v] & V).count();
		num >>= 1;
		if((k * (k - 1) >> 1) - num <= num - eps)
		  continue;
		--p;
		all.push_back(s);
		for(auto v : s){
			f[v] ^= V;
			f[v][v] = 0;
		}
	}
	int msum = 0;
	for(int i = 1; i <= n; ++i)
	  msum += f[i].count();
	msum >>= 1;
	report(msum); 
	for(auto s : all)
	  invert(s);
}