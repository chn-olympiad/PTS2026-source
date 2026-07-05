#include "starmap.h"
#include <bits/stdc++.h>
#define pb push_back
#define fi first
#define se second
using namespace std; bool MEM;
using ll=long long; using ld=long double;
using pii=pair<int,int>; using pll=pair<ll,ll>;
const int I=1e9;
const ll J=1e18;
void www() {
//	freopen("starmap1.in","r",stdin);
//	freopen("starmap.out","w",stdout);
}
void init(int c, int t) {
    return;
}
int a[207][207];
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> vv) {
	vector<vector<int>> v;
	for (int s=0;s<1<<n;s++) if (__builtin_popcount(s)==k) {
		vector<int> tmp;
		for (int i=0;i<n;i++) if (s>>i&1) tmp.pb(i+1);
		v.pb(tmp);
	} 
	pii mxx={-1,0};
	for (int s=0;s<1<<v.size();s++) if (__builtin_popcount(s)<=p) {
		for (int i=1;i<=n;i++) for (int j=i+1;j<=n;j++) a[i][j]=0;
		for (int i=1;i<=m;i++) a[u[i-1]][vv[i-1]]=1;
		for (int i=0;i<v.size();i++) if (s>>i&1) {
			for (int j:v[i]) for (int k:v[i]) if (j<k) a[j][k]^=1;
		}
		int c=0;
		for (int i=1;i<=n;i++) for (int j=i+1;j<=n;j++) c+=a[i][j];
		mxx=max(mxx,pii{c,s});
	}
	report(mxx.fi);
	int s=mxx.se;
	for (int i=0;i<v.size();i++) if (s>>i&1) invert(v[i]);
}
/*
这题为啥要弄成函数式来着。应该是方案的输出量太大了。 
又构造方案？？

每次可以选择 k 个点然后把这 k 个点之间的图取反
求至多 p>=n(n-1)/2 次操作之后边数的最大值，并构造方案。
n<=500,k<=n-2,n(n-1)/2<=p<=2e5,>=1.5s,

k<=n-2 好像是一个非常重要的限制啊
还有这个 n(n-1)/2 不知道是用来干啥的
估计是 p=n(n-1)/2 时一定能操作到最大值。 
首先答案看起来并不是完全图
然后应该怎么获得暴力分。
怎么无法获得暴力分？？

感觉肯定存在某个 key observation
要不写个代码看一眼吧。

猜测是答案为完全图 - O(1) 条边。 
 
不是
为什么一分都没有啊？？？ 
*/
/* 
#include <bits/stdc++.h>
#include "starmap.h"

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
	www();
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
