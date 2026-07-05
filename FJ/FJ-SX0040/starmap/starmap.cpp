#include "starmap.h"
#include <cstdio>
#include <cstdlib>
#include <cctype>
#include <cmath>
#include <algorithm>
#include <vector>
#define FOR(i,a,b) for(int i = (a);i <= (b);++i)
#define REP(i,a,b) for(int i = (a);i >= (b);--i)
#define ve std::vector
#define pb push_back
static int C,T;
void init(int c, int t) {
    C = c,T = t;
    return;
}
const int N = 5e2+10,nf = 1e9+10;
static bool e[N][N];
static int stk[N],tp,gans,gstk[N],gtp;
inline int cal(int *p,int &tp){
    int ans = 0;
    // printf("tp:%d\n",tp);
    // FOR(i,1,tp)printf("%d ",p[i]);putchar(10);
    FOR(i,1,tp)FOR(j,i+1,tp)ans+=e[p[i]][p[j]]?-1:1;
    // printf("cal:%d\n",ans);
    return ans;
}
inline void rev(int *p,int &tp){
    FOR(i,1,tp)FOR(j,i+1,tp)e[p[i]][p[j]]^=1,e[p[j]][p[i]]^=1;
}
void dfs(int wei,int re){
    if(!wei&&re)return;
    if(!re){
        int tmp = cal(stk,tp);
        if(gans<tmp){
            gans = tmp;
            FOR(i,1,tp)gstk[i] = stk[i];
        }
        return;
    }
    stk[++tp] = wei;
    dfs(wei-1,re-1);
    --tp;
    dfs(wei-1,re);
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
    // report(1);
    //init e
    FOR(i,1,n)FOR(j,1,n)e[i][j] = 0;
    FOR(i,0,m-1)e[u[i]][v[i]] = e[v[i]][u[i]] = 1;
    //tan
    int ans = 0;
    FOR(i,1,n)FOR(j,i+1,n)ans+=e[i][j];
    // printf("ans:%d\n",ans);
    ve<int> ou[N];
    int mx = 0;
    FOR(i,1,p){
        gans = -nf;
        dfs(n,k);
        // printf("gans:%d re:%d\n",gans,cal(gstk,k));
        // FOR(j,1,k)printf("%d ",gstk[j]);putchar(10);
        if(gans<0)break;
        mx = i;
        FOR(j,1,k)ou[i].pb(gstk[j]);
        ans+=gans;
        rev(gstk,k);
    }
    //output
    // printf("ans:%d\n",ans);
    report(ans);
    FOR(i,1,mx)invert(ou[i]);
}
