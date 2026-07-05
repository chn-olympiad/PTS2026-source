#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;

namespace grader {
    int n, k, p, m, c;
    struct Bitset {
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


mt19937 wdz(time(0));
int zg,vis[510][510],st[510],tp,id[510],mx;
vector<vector<int> >ans,an;
vector<int>now;
void init(int c,int t){
	return;
}
void report(int c);
void invert(std::vector<int> s);
inline void solve(){
	for(int i=1;i<=tp;i++){
		now[i-1]=st[i];
		for(int j=i+1;j<=tp;j++){
			vis[min(st[i],st[j])][max(st[i],st[j])]^=1;
		}
	}
	tp=0;
	ans.push_back(now);
	return;
}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
	if(k==2){
		report(n*(n-1)/2);
		for(int i=1;i<=n;i++){
			for(int j=1;j<=n;j++){
				vis[i][j]=0;
			}
		}
		vector<int>().swap(now);
		now.push_back(0),now.push_back(0);
		for(int i=0;i<u.size();i++){
			vis[min(u[i],v[i])][max(u[i],v[i])]=1;
		}
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				if(!vis[i][j]){
					now[0]=i,now[1]=j;
					invert(now);
				}
			}
		}
		return;
	}
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			vis[i][j]=0;
		}
		id[i]=i;
	}
	mx=0;
	int ci=1e8/n/n/n;
	while(ci--){
		for(int i=1;i<=n;i++){
			for(int j=1;j<=n;j++){
				vis[i][j]=0;
			}
			id[i]=i;
		}
		shuffle(id+1,id+1+n,wdz);
		ans.clear();
		now.clear();
		for(int i=1;i<=k;i++){
			now.push_back(i);
		}
		for(int i=0;i<u.size();i++){
			vis[min(u[i],v[i])][max(u[i],v[i])]=1;
		}
		for(int i=1;i<=n;i++){
			tp=0;
			for(int j=i+1;j<=n;j++){
				if(!vis[min(id[i],id[j])][max(id[i],id[j])]){
					st[++tp]=id[j];
				}
				if(tp==k-1){
					st[++tp]=id[i];
					solve();
				}
			}
		}
		zg=0;
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				if(vis[i][j]){
					zg++;
				}
			}
		}
		if(zg>mx){
			mx=zg;
			an=ans;
		}
	}
	report(mx);
	for(int i=0;i<min((int)an.size(),p);i++){
		invert(an[i]);
	}
	return;
}



signed main() {
	freopen("starmap4.in","r",stdin);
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
