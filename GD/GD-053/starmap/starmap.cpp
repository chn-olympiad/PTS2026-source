#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
void init(int c, int t);
void starmap(int n, int m, int k, int p, vector<int> u,vector<int> v);
void report(int c);
void invert(std::vector<int> s);

#define pb push_back
int cid;
void init(int c,int t){cid=c;}
const int maxn=510;
int n,m,k,p;
bool e[maxn][maxn];
vector<int> ans[maxn*maxn/2];int tp;
void mdf(vector<int> a){
    for(int i=0;i<k;i++){
        for(int j=i+1;j<k;j++)e[a[i]][a[j]]^=1,e[a[j]][a[i]]^=1;
    }
    ans[++tp]=a;
}
namespace sub2{
    void sovle(){
        report(n*(n-1)/2);
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++)if(!e[i][j])invert({i,j});
        }
    }
}
namespace sub3{
    int id[maxn],d[maxn];
    void sovle(){
        for(int i=1;i<=n;i++){
            d[i]=0;
            for(int j=1;j<=n;j++)if(i!=j&&!e[i][j])d[i]^=1;
        }
        for(int i=1;i<=n;i++)id[i]=i;
        // for(int i=1;i<=n;i++)cout<<" "<<d[i]<<" ";cout<<"\n";
        for(int i=1;i<=n;i++){
            int p=i;for(int j=i;j<=n;j++)if(!d[id[j]])p=j;
            swap(id[i],id[p]);
            for(int j=1,lst=0;j<=n;j++)if(i!=j&&!e[id[i]][id[j]]){
                if(lst)mdf({id[i],id[j],lst}),lst=0;
                else lst=id[j];
            }
        }
        int res=0;for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++)res+=e[i][j];
        }
        report(res);
        for(int i=1;i<=tp;i++)invert(ans[i]);
    }
}
void starmap(int N, int M, int K, int P, vector<int> U,vector<int> V){
    n=N,m=M,k=K,p=P;tp=0;
    // cout<<n<<" "<<m<<" "<<k<<" "<<p<<"\n";
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++)e[i][j]=0;
    }
    for(int i=0;i<m;i++)e[U[i]][V[i]]=e[V[i]][U[i]]=1;
    if(k==2)return sub2::sovle();
    if(k==3)return sub3::sovle();

}

// namespace grader {
//     int n, k, p, m, c;
//     struct Bitset {
//         std::vector<uint64_t> b;
//         Bitset(int n) {b.resize((n + 63) >> 6);}
//         void set(int x) {b[x >> 6] |= 1ull << (x & 63);}
//         void reset(int x) {b[x >> 6] &= ~(1ull << (x & 63));}
//         int ask(int x) {return b[x >> 6] >> (x & 63) & 1;}
//         void operator^=(const Bitset &B) {
//             for (size_t i = 0; i < b.size(); i++)
//                 b[i] ^= B.b[i];
//         }
//         int count() {
//             int r = 0;
//             for (size_t i = 0; i < b.size(); i++)
//                 r += __builtin_popcountll(b[i]);
//             return r;
//         }
//     };
//     std::vector<Bitset> B;
//     void ensure(bool expr) {
//         if (!expr) {
//             std::cout << "Invalid operation." << std::endl;
//             exit(0);
//         }
//     }
//     void init() {
//         m = 0;
//         c = -1;
//         B.assign(n, n);
//     }
//     void add(int u, int v) {
//         B[--u].set(--v);
//     }
//     void report(int c) {
//         ensure(grader::c == -1);
//         ensure(0 <= c and c <= n * (n - 1) / 2);
//         grader::c = c;
//     }
//     void invert(const std::vector<int> &s) {
//         ensure(c != -1);
//         ensure(static_cast<int>(s.size()) == k);
//         ensure(m < p);
//         m++;
//         Bitset F(n);
//         for (int i = 0; i < k; i++) {
//             ensure(1 <= s[i] and s[i] <= n and !F.ask(s[i] - 1));
//             F.set(s[i] - 1);
//         }
//         for (int i = 0; i < n; i++)
//             if (F.ask(i)) {
//                 F.reset(i);
//                 B[i] ^= F;
//             }
//     }
//     void output() {
//         int r = 0;
//         for (int i = 0; i < n; i++)
//             r += B[i].count();
//         std::cout << c << ' ' << (r == c) << std::endl;
//     }
// }
// void report(int c) {
//     grader::report(c);
// }
// void invert(std::vector<int> s) {
//     grader::invert(s);
// }

// signed main() {
//     freopen("starmap.in","r",stdin);
//     freopen("starmap.out","w",stdout);
//     time_t st=clock();
//     int c, t;
//     std::cin >> c >> t;
//     init(c, t);
//     for (int i = 1; i <= t; i++) {
//         int n, m, k, p;
//         std::cin >> n >> m >> k >> p;
//         grader::n = n;
//         grader::k = k;
//         grader::p = p;
//         std::vector<int> u(m), v(m);
//         grader::init();
//         for (int j = 0; j < m; j++)
//             std::cin >> u[j] >> v[j], grader::add(u[j], v[j]);
//         starmap(n, m, k, p, u, v);
//         grader::output();
//     }
//     time_t ed=clock();
//     cerr<<(ed-st)<<" ms\n";
//     return 0;
// }
