#include "starmap.h"
#define for1(i,a,b) for(int i=(a);i<=(b);++i)
#define for2(i,a,b) for(int i=(a);i>=(b);--i)
#define pb push_back
#define fi first
#define se second
using namespace std;
typedef long long LL;
typedef pair<int,int> P;
const int N = 1e5 + 5;
const int M = 1e5 + 5;
const int mod = 998244353;

bool ma[505][505];
int nn,kk,cnt,ans;

// void dfs(int x,int cnt){
//     if(x==p+1) {
//         ans=max(ans,cnt);
//         return ;
//     }
// }

void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    memset(ma,0,sizeof ma);
    for1(i,0,m-1) ma[min(u[i],v[i])][min(u[i],v[i])]]=1;
    nn=n,kk=k,ans=m;
    // dfs(1,m);
    report(n*(n-1)/2);
}
