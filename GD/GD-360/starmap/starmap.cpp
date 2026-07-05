#include<bits/stdc++.h>
#include"starmap.h"
#define vi vector<int>
#define mst(a,x) memset(a,x,sizeof a)
#define pb push_back
using namespace std;
const int N=510;
void init(int c,int t) {
	
}
int d[N],mp[N][N];
void inv(vi v) {
	invert(v);
//	for(int x:v) printf("%d ",x);
//	puts("");
}
void starmap(int n,int m,int k,int p,vi u,vi v) {
	mst(mp,0);
	for(int i=0;i<=n;i++) d[i]=0;
	for(int i=0;i<m;i++) u[i]--,v[i]--;
	int tt=n*(n-1)/2;
	if(k&1) {
		for(int i=0;i<m;i++) d[u[i]]++,d[v[i]]++;
		int ct=0;
		for(int i=0;i<n;i++) if((d[i]&1)!=(n-1&1)) ct++;
		report(tt-ct/2);
		if(k>3) return;
		for(int i=0;i<n;i++) for(int j=0;j<n;j++) if(i!=j) mp[i][j]=1;
		for(int i=0;i<m;i++) mp[u[i]][v[i]]=mp[v[i]][u[i]]=0;
		for(int i=1;i<n;i++) for(int j=i+1;j<n;j++) if(mp[i][j]) {
			vi v={1,i+1,j+1};
			inv(v);
			mp[0][i]^=1,mp[i][0]^=1;
			mp[i][j]^=1,mp[j][i]^=1;
			mp[0][j]^=1,mp[j][0]^=1;
		}
		vi vc;
		for(int i=1;i<n;i++) if(mp[0][i]) vc.pb(i);
//		for(int i=1;i<n;i++) printf("%d\n",mp[0][i]);
		for(int i=1;i<vc.size();i+=2) {
			vi v={1,vc[i-1]+1,vc[i]+1};
			inv(v);
		}
	} else if(!(k&1)) {
		if((tt&1)==(m&1)) report(tt);
		else report(tt-1);
	}
}
/*
k=4 将ab转移到ac方法 
0 1 3 4
0 1 3 5
0 1 4 5
0 2 3 4
0 2 3 5
0 2 4 5

将ab转移到cd方法
0 1 4 5
0 2 3 4
0 2 3 5
1 2 3 4
1 2 3 5 

k为偶数时，答案为n*(n-1)/2或n*(n-1)/2-1 -> 看m和tt奇偶性 
k为奇数时，n-1-每个点度数奇偶性不变 -> ct：和n-1奇偶性不同的点数，答案为n*(n-1)/2-ct/2
*/

/*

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

signed main() {
//	freopen("starmap6.in","r",stdin);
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
*/
