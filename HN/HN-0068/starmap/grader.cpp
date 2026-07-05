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
        for (int i = 0; i < n; i++) {
            r += B[i].count();
        }

       // cout << r << "\n";
        std::cout << c << ' ' << (r == c) << std::endl;
    }
}
void report(int c) {
    grader::report(c);
}
void invert(std::vector<int> s) {
    grader::invert(s);
}
bool a[(1<<18)][18][18],f[18][18];
std::map<int,int> mp;
int sum;
std::vector<int> qq;
void init(int c, int t) {
    for (int i=0; i<(1<<18); i++) {
        for (int l=0; l<18; l++) {
            for (int r=l+1; r<18; r++) {
                if (((i>>l) & 1) && (i>>r & 1)) {
                    a[i][l][r]=1;
                }
            }
        }
    }
    return;
}
void dfs(int o,int n,int k,std::vector<int> q) {
    if (o>=n || sum==(n-1)*n/2) {
        return;
    }
    //cout << o << " " << sum << "\n";
    for (int i=0; i<(1<<n); i++) {
        int u=0;
        for (int j=0; j<n; j++) {
            u+=((i>>j)&1);
        }
        if (u==k && !mp[i]) {
            int ans=0,lst=0;
            for (int l=0; l<n; l++) {
                for (int r=l+1; r<n; r++) {
                    lst+=f[l][r];
                    f[l][r]^=a[i][l][r];
                    ans+=f[l][r];
                }
            }
            if(lst>=ans) {
                for (int l=0; l<n; l++) {
                    for (int r=l+1; r<n; r++) {
                        f[l][r]^=a[i][l][r];
                    }
                }
                continue;
            }
            mp[i]=1;
            q.push_back(i);
            if (ans>sum) {
                qq=q;
            }
            sum=std::max(sum,ans);
            dfs(o+1,n,k,q);
            q.pop_back();
            mp[i]=0;
            for (int l=0; l<n; l++) {
                for (int r=l+1; r<n; r++) {
                    f[l][r]^=a[i][l][r];
                }
            }
        }
    }
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    if (n>18) {
        report(n*(n-1)/2);
        invert({0,0});
        return;
    }
    for (int i=0; i<n; i++) {
        for (int j=0; j<n; j++) {
            f[i][j]=0;
        }
    }
    for (int i=0; i<m; i++) {
        f[std::min(u[i],v[i])-1][std::max(u[i],v[i])-1]=1;
    }
    std::vector<int>_;
    sum=0;
    dfs(0,n,k,_);
    //std::cout << sum << "\n";
    report(sum);
    for (int x : qq) {
        _.clear();
        for (int i=0; i<n; i++) {
            if ((x>>i) & 1) {
                _.push_back(i+1);
                //cout << i+1 << " ";
            }
        }
        //cout << "\n";
        invert(_);
    }
}
signed main() {
    freopen("starmap3.in","r",stdin);
    //freopen("starmap.out","w",stdout);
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
