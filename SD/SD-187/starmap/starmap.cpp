#include<bits/stdc++.h>
#include "starmap.h"
//#define int long long
//#define endl '\n'
#define si signed 
#define ui unsigned
#define ull ui long long
#define lll __int128
#define rep(i,x,y) for(int i=x;i<=y;++i)
#define per(i,x,y) for(int i=x;i>=y;--i)
#define at(x,y) for(auto x:y)
#define fst ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
#define fp(s) string sssss=s;freopen((sssss+".in").c_str(),"r",stdin);freopen((sssss+".out").c_str(),"w",stdout);
#define eush emplace
#define pb push_back
#define pf push_front
#define pob pop_back
#define pof pop_front
#define eb emplace_back
using namespace std;
//namespace grader {
//    int n, k, p, m, c;
//    struct Bitset {
//        std::vector<uint64_t> b;
//        Bitset(int n) {b.resize((n + 63) >> 6);}
//        void set(int x) {b[x >> 6] |= 1ull << (x & 63);}
//        void reset(int x) {b[x >> 6] &= ~(1ull << (x & 63));}
//        int ask(int x) {return b[x >> 6] >> (x & 63) & 1;}
//        void operator^=(const Bitset &B) {
//            for (size_t i = 0; i < b.size(); i++)
//                b[i] ^= B.b[i];
//        }
//        int count() {
//            int r = 0;
//            for (size_t i = 0; i < b.size(); i++)
//                r += __builtin_popcountll(b[i]);
//            return r;
//        }
//    };
//    std::vector<Bitset> B;
//    void ensure(bool expr) {
//        if (!expr) {
//            std::cout << "Invalid operation." << std::endl;
//            exit(0);
//        }
//    }
//    void init() {
//        m = 0;
//        c = -1;
//        B.assign(n, n);
//    }
//    void add(int u, int v) {
//        B[--u].set(--v);
//    }
//    void report(int c) {
////    	cout<<c<<endl;
//        ensure(grader::c == -1);
//        ensure(0 <= c and c <= n * (n - 1) / 2);
//        grader::c = c;
//    }
//    void invert(const std::vector<int> &s) {
////    	cout<<m<<endl;
//        ensure(c != -1);
//        ensure(static_cast<int>(s.size()) == k);
//        ensure(m < p);
//        m++;
//        Bitset F(n);
//        for (int i = 0; i < k; i++) {
//            ensure(1 <= s[i] and s[i] <= n and !F.ask(s[i] - 1));
//            F.set(s[i] - 1);
//        }
//        for (int i = 0; i < n; i++)
//            if (F.ask(i)) {
//                F.reset(i);
//                B[i] ^= F;
//            }
//    }
//    void output() {
//        int r = 0;
//        for (int i = 0; i < n; i++)
//            r += B[i].count();
//        std::cout << c << ' ' << (r == c) << std::endl;
//    }
//}
//void report(int c) {
//    grader::report(c);
//}
//void invert(std::vector<int> s) {
//    grader::invert(s);
//}
//my code start
const int N=505;
int ind[N];
set<int>g[N];
bool vis[N][N];
void init(int c,int t){
	
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
	if(k==2){
		report(n*(n-1)>>1);
		return;
	}
	rep(i,0,n+1) g[i].clear();
	rep(i,0,n+1) ind[i]=0;
	rep(i,1,n) ind[i]=n-1;
	rep(i,0,n+1)
		rep(j,0,n+1) vis[i][j]=0;
	rep(i,1,n) vis[i][i]=1;
	rep(i,0,m-1) --ind[u[i]];
	rep(i,0,m-1) --ind[v[i]];
	rep(i,0,m-1) vis[u[i]][v[i]]=vis[v[i]][u[i]]=1;
	rep(i,1,n)
		rep(j,1,n)
			if(!vis[i][j]) g[i].eush(j); 
	int sum=m;
	rep(i,1,n) sum+=ind[i]>>1;
//	rep(i,1,n) cout<<ind[i]<<' ';
//	cout<<endl;
	rep(i,1,n)
		if(ind[i]&1){
			int v=-1;
			at(x,g[i])
				if(ind[x]&1){
					v=x;
					break;
				}
//			cout<<i<<' '<<v<<endl;
//			at(x,g[i]) cout<<x<<' ';
//			cout<<endl;
			if(~v){
				g[i].erase(v);
				g[v].erase(i);
				--ind[i];
				--ind[v];
				continue;
			}
			rep(j,1,n)
				if((i!=j)&&(ind[j]&1)){
					g[i].eush(j);
					g[j].eush(i);
					++ind[i];
					++ind[j];
//					cout<<i<<' '<<j<<endl;
					break;
				}
		}
//	cout<<sum<<endl;
	if(k*(k-1)&2) report(sum);
	else{
		bool flag=1;
		rep(i,1,n)
			if(ind[i]&1) flag=0;
		if(!flag) report(sum-1);
		else report(sum-3);
	}
	if(k==3){
//		rep(i,1,n) cout<<ind[i]<<' ';
//		cout<<endl;
//		rep(i,1,n) cout<<g[i].size()<<' ';
//		cout<<endl;
		rep(i,1,n){
//			rep(j,1,n) cout<<g[j].size()<<' ';
//			cout<<endl;
//			cout<<(g[2].find(1)==g[2].end())<<endl;
			while(!g[i].empty()){
				int u=*g[i].begin();
				g[i].erase(u);
				int v=*g[i].begin();
				g[i].erase(v);
				g[u].erase(i);
				g[v].erase(i);
				if(g[u].find(v)==g[u].end()){
					g[u].eush(v);
					g[v].eush(u);
				}else{
					g[u].erase(v);
					g[v].erase(u);
				}
//				cout<<i<<' '<<u<<' '<<v<<endl;
				invert({i,u,v});
			}
		}
	}
}
//my code end
//signed main() {
//    int c, t;
//    std::cin >> c >> t;
//    init(c, t);
//    for (int i = 1; i <= t; i++) {
//        int n, m, k, p;
//        std::cin >> n >> m >> k >> p;
//        grader::n = n;
//        grader::k = k;
//        grader::p = p;
//        std::vector<int> u(m), v(m);
//        grader::init();
//        for (int j = 0; j < m; j++)
//            std::cin >> u[j] >> v[j], grader::add(u[j], v[j]);
//        starmap(n, m, k, p, u, v);
//        grader::output();
//    }
//    return 0;
//}
