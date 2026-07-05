#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

void init(int c, int t);
vector<int> perm(int n);
int query(int l, int r);

int cid;
void init(int c,int t){cid=c;}
bool in(int l,int r){return l<=cid&&cid<=r;}
const int maxn=30010;
#define pii pair<int,int>
#define fi first
#define se second
map<pii,int> mp;
int ask(int l,int r){
    if(mp.find({l,r})!=mp.end())return mp[{l,r}];
    return mp[{l,r}]=query(l,r);
}
int f[maxn];
int fd(int x){
    if(f[x]==x)return x;
    return f[x]=fd(f[x]);
}
vector<int> perm(int n){
    vector<int> a(n,-1);mp.clear();
    int ll=0,rr=n-1,res=n-1;
    while(ll<=rr){
        int mid=ll+rr>>1;
        if(ask(0,mid)>0)res=mid,rr=mid-1;
        else ll=mid+1;
    }
    for(int i=0;i<=n;i++)f[i]=i;
    a[res]=0;f[res]=res+1;
    int v=1,pl=res,pr=res;
    while(v<n){
        if(ask(0,pr)>v){
            int res;
            if(in(13,14)){
                int ll=0,rr=pl-1;res=ll;
                while(ll<=rr){
                    int mid=ll+rr>>1;
                    if(ask(mid,pr)>v)res=mid,ll=mid+1;
                    else rr=mid-1;
                }
            }
            else{
                res=pl-1;while(ask(res,pr)==v)res--;
            }
            a[res]=v;f[res]=res+1;v++;
            int nw=ask(res,pr);
            for(int j=fd(res);j<=pr&&v<nw;j=fd(j)){
                a[j]=v,v++;f[j]=fd(j+1);
            }
            pl=res;
        }
        else{
            int res;
            if(in(13,14)){
                int ll=pr+1,rr=n-1;res=rr;
                while(ll<=rr){
                    int mid=ll+rr>>1;
                    if(ask(pl,mid)>v)res=mid,rr=mid-1;
                    else ll=mid+1;
                }
            }
            else{
                res=pr+1;while(ask(pl,res)==v)res++;
            }
            a[res]=v;f[res]=res+1;v++;
            int nw=ask(pl,res);
            for(int j=fd(pl);j<res&&v<nw;j=fd(j)){
                a[j]=v,v++;f[j]=fd(j+1);
            }
            pr=res;
        }
        // cout<<pl<<" "<<pr<<" "<<v<<"\n";
    }
    // for(int i=0;i<n;i++)cout<<a[i]<<" ";cout<<"\n";
    return a;
}

// namespace grader {
//     int n, m;
//     std::vector<int> p;
//     int ask(std::vector<int> w) {
//         std::vector<int> s(n);
//         for (int x: w) s[x] = 1;
//         for (int i = 0; i < n; i++)
//             if (!s[i])
//                 return i;
//         return n;
//     }
//     int query(int l, int r) {
//         if (l < 0 or r > n - 1 or l > r) {
//             std::cout << "Invalid operation." << std::endl;
//             exit(0);
//         }
//         m++;
//         return ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
//     }
// }
// int query (int l, int r) {
//     return grader::query(l, r);
// }

// signed main() {
//     freopen("perm.in","r",stdin);
//     freopen("perm.out","w",stdout);

//     int c, t, m = 0;
//     std::cin >> c >> t;
//     init(c, t);
//     for (int i = 1; i <= t; i++) {
//         int n;
//         std::cin >> n;
//         std::vector<int> p(n);
//         for (int j = 0; j < n; j++) std::cin >> p[j];
//         grader::n = n;
//         grader::m = 0;
//         grader::p = p;
//         auto q = perm(n);
//         if (static_cast<int>(q.size()) != n) {
//             std::cout << "Invalid operation." << std::endl;
//             return 0;
//         }
//         std::vector<int> f(n);
//         for (int j = 0; j < n; j++) {
//             if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
//                 std::cout << "Wrong answer." << std::endl;
//                 return 0;
//             }
//             f[q[j]] = 1;
//         }
//         for (int l = 0; l < n; l++)
//             for (int r = l + 1; r < n; r++) {
//                 int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
//                 int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
//                 if (resp != resq) {
//                     std::cout << "Wrong answer." << std::endl;
//                     return 0;
//                 }
//             }
//         m = std::max(m, grader::m);
//     }
//     std::cout << "Correct.\n" << m << std::endl;
//     return 0;
// }
