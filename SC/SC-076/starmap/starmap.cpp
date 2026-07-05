#include<bits/stdc++.h>
//#define local
#ifndef local
#include "starmap.h"
#endif
#ifdef local
void report(int c);
void invert(std::vector<int> s);
#endif
using namespace std;
const int N=505,INF=2e9,mod=998244353;
#define rep(i,l,r)	for(int i=(l);i<=(r);i++)
#define atrep(i,l,r)	for(int i=(r);i>=(l);i--)

void init(int c, int t) {
	return;
}

vector<int>zt;
unordered_map<int,int>id;
int tot=0;
int G[N][N];
int ans[N];
int ANS=0;
void init(int n){
	tot=0;
	ANS=0;
	id.clear();
	rep(i,1,n){
		rep(j,1,n){
			G[i][j]=0;
		}
	}
	zt.clear();
}
inline int popcount(int S){
	int res=0;
	while(S){
		res+=(S%2);
		S/=2;
	}
	return res;
}

void dfs(int u,int n,int p){
	int res=0;
	rep(i,1,n){
		rep(j,i+1,n){
			if(G[i][j]==1){
				res++;	
			}
		}
	}
	ANS=max(ANS,res);
	if(u==p+1){	
		return;
	}
	for(auto it:zt){
		vector<int>now;
		rep(i,1,n){
			if((it>>(i-1))&1){
				now.push_back(i);
			}
		}
		for(auto l:now){
			for(auto r:now){
				if(l==r)	continue;
				G[l][r]^=1;
				G[r][l]^=1;
			}
		}
		dfs(u+1,n,p);
		for(auto l:now){
			for(auto r:now){
				if(l==r)	continue;
				G[l][r]^=1;
				G[r][l]^=1;
			}
		}
	}
//	cout<<endl;
	
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
	init(n);
//	p=0;
	rep(S,1,(1<<n)-1){
		if(popcount(S)==k){
			zt.push_back(S);
			id[S]++;
		}
	}
	rep(i,0,m-1){
		G[u[i]][v[i]]=1;
		G[v[i]][u[i]]=1;
	}
	dfs(1,n,p);
	report(ANS);
}

#ifdef local
namespace grader {
	int n, k, p, m, c;
	struct Bitset { //recall
		std::vector<uint64_t> b;
		Bitset(int n) {b.resize((n + 63) >> 6);}
		void set(int x) {b[x >> 6] |= 1ull << (x & 63);}
		void reset(int x) {b[x >> 6] &= ~(1ull << (x & 63));}
		int ask(int x) {return b[x >> 6] >> (x & 63) & 1;}
		void operator^=(const Bitset &B) {
			for (size_t i = 0; i < b.size(); i++)
				b[i] ^= B.b[i];
		}
		int count() {
			int r = 0;
			for (size_t i = 0; i < b.size(); i++)
				r += __builtin_popcountll(b[i]);
			return r;
		}
	};
	std::vector<Bitset> B;
	void ensure(bool expr) {
		if (!expr) {
			std::cout << "Invalid operation." << std::endl;
			exit(0);
		}
	}
	void init() {
		m = 0;
		c = -1;
		B.assign(n, n);
	}
	void add(int u, int v) {
		B[--u].set(--v);
	}
	void report(int c) {
		ensure(grader::c == -1);
		ensure(0 <= c and c <= n * (n - 1) / 2);
		grader::c = c;
	}
	void invert(const std::vector<int> &s) {
		ensure(c != -1);
		ensure(static_cast<int>(s.size()) == k);
		ensure(m < p);
		m++;
		Bitset F(n);
		for (int i = 0; i < k; i++) {
			ensure(1 <= s[i] and s[i] <= n and !F.ask(s[i] - 1));
			F.set(s[i] - 1);
		}
		for (int i = 0; i < n; i++)
			if (F.ask(i)) {
				F.reset(i);
				B[i] ^= F;
			}
	}
	void output() {
		int r = 0;
		for (int i = 0; i < n; i++)
			r += B[i].count();
		std::cout << c << ' ' << (r == c) << std::endl;
	}
}
void report(int c) {
	grader::report(c);
}
void invert(std::vector<int> s) {
	grader::invert(s);
}

signed main() {
	int c, t;
	std::cin >> c >> t;
	init(c, t);
	for (int i = 1; i <= t; i++) {
		int n, m, k, p;
		std::cin >> n >> m >> k >> p;
		grader::n = n;
		grader::k = k;
		grader::p = p;
		std::vector<int> u(m), v(m);
		grader::init();
		for (int j = 0; j < m; j++)
			std::cin >> u[j] >> v[j], grader::add(u[j], v[j]);
		starmap(n, m, k, p, u, v);
		grader::output();
	}
	return 0;
}
#endif

/*
星图铺就的，未必是归途。
但有人循着它，便不算迷路。
*/