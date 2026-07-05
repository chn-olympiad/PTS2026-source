// #ifdef cjr
// #include <bits/stdc++.h>
// #include "starmap.h"

// namespace grader {
// 	int n, k, p, m, c;
// 	struct Bitset {
// 		std::vector<uint64_t> b;
// 		Bitset(int n) {b.resize((n + 63) >> 6);}
// 		void set(int x) {b[x >> 6] |= 1ull << (x & 63);}
// 		void reset(int x) {b[x >> 6] &= ~(1ull << (x & 63));}
// 		int ask(int x) {return b[x >> 6] >> (x & 63) & 1;}
// 		void operator^=(const Bitset &B) {
// 			for (size_t i = 0; i < b.size(); i++)
// 				b[i] ^= B.b[i];
// 		}
// 		int count() {
// 			int r = 0;
// 			for (size_t i = 0; i < b.size(); i++)
// 				r += __builtin_popcountll(b[i]);
// 			return r;
// 		}
// 	};
// 	std::vector<Bitset> B;
// 	void ensure(bool expr) {
// 		if (!expr) {
// 			std::cout << "Invalid operation." << std::endl;
// 			exit(0);
// 		}
// 	}
// 	void init() {
// 		m = 0;
// 		c = -1;
// 		B.assign(n, n);
// 	}
// 	void add(int u, int v) {
// 		B[--u].set(--v);
// 	}
// 	void report(int c) {
// 		ensure(grader::c == -1);
// 		ensure(0 <= c and c <= n * (n - 1) / 2);
// 		grader::c = c;
// 	}
// 	void invert(const std::vector<int> &s) {
// 		ensure(c != -1);
// 		ensure(static_cast<int>(s.size()) == k);
// 		ensure(m < p);
// 		m++;
// 		Bitset F(n);
// 		for (int i = 0; i < k; i++) {
// 			ensure(1 <= s[i] and s[i] <= n and !F.ask(s[i] - 1));
// 			F.set(s[i] - 1);
// 		}
// 		for (int i = 0; i < n; i++)
// 			if (F.ask(i)) {
// 				F.reset(i);
// 				B[i] ^= F;
// 			}
// 	}
// 	void output() {
// 		int r = 0;
// 		for (int i = 0; i < n; i++)
// 			r += B[i].count();
// 		std::cout << c << ' ' << r << ' ' << (r == c) << std::endl;
// 	}
// }
// void report(int c) {
// 	grader::report(c);
// }
// void invert(std::vector<int> s) {
// 	grader::invert(s);
// }
// void init(int c,int t);
// void starmap(int n, int m, int k, int p, std::vector<int> u,
// 	std::vector<int> v);
// signed main() {
// 	int c, t;
// 	std::cin >> c >> t;
// 	init(c, t);
// 	for (int i = 1; i <= t; i++) {
// 		int n, m, k, p;
// 		std::cin >> n >> m >> k >> p;
// 		grader::n = n;
// 		grader::k = k;
// 		grader::p = p;
// 		std::vector<int> u(m), v(m);
// 		grader::init();
// 		for (int j = 0; j < m; j++)
// 			std::cin >> u[j] >> v[j], grader::add(u[j], v[j]);
// 		starmap(n, m, k, p, u, v);
// 		grader::output();
// 	}
// 	return 0;
// }
// #endif
#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
#define For(i,l,r) for(int i=(l);i<=(r);++i)
#define Rof(i,l,r) for(int i=(l);i>=(r);--i)
int SUB,T;
void init(int c,int t){
	SUB=c,T=t;
	return ;
}
mt19937 rnd(chrono::steady_clock().now().time_since_epoch().count());
vector<int> all,val,id;
const int N=105;
bool e[N][N];
void starmap(int n,int m,int k,int p,vector<int> U,vector<int> V){
	all.clear();
	For(s,0,(1<<n)-1) if(__builtin_popcount(s)==k) all.push_back(s);
	val.resize(all.size()),id.resize(all.size());
	For(i,1,n) For(j,i+1,n) e[i][j]=0;
	For(i,0,m-1){
		int u=U[i],v=V[i];
		if(u>v) swap(u,v);
		e[u][v]=1;
	}
	int ans=m,pos=-1;vector<int> res;
	int now=m;
	For(_,0,p-1){
		For(_s,0,(int)all.size()-1){
			int s=all[_s];
			vector<int> t;
			For(i,1,n) if(s&(1<<(i-1))) t.push_back(i);
			int del=0;
			For(_u,0,(int)t.size()-1){
				int u=t[_u];
				For(_v,_u+1,(int)t.size()-1){
					int v=t[_v];
					if(!e[u][v]) del++;
					else del--;
				}
			}
			val[_s]=del;
		}
		For(i,0,(int)all.size()-1) id[i]=i;
		sort(id.begin(),id.end(),[](int i,int j){
			return val[i]>val[j];
		});
		int who=rnd()%min(3,(int)all.size());
		int s=all[id[who]];
		vector<int> t;
		For(i,1,n) if(s&(1<<(i-1))) t.push_back(i);
		For(_u,0,(int)t.size()-1){
			int u=t[_u];
			For(_v,_u+1,(int)t.size()-1){
				int v=t[_v];
				if(!e[u][v]) now++;
				else now--;
				e[u][v]^=1;
			}
		}
		res.push_back(s);
		if(now>ans) ans=now,pos=_;
	}
	report(ans);
	For(_,0,pos){
		int s=res[_];
		vector<int> t;
		For(i,1,n) if(s&(1<<(i-1))) t.push_back(i);
		invert(t);
	}
}
