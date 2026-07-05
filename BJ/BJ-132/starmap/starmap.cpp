#include "starmap.h"
#include <vector>
#include <set>

const int maxn=500+10;
int N,K,grp[maxn][maxn],gans;
std::set<int> vis;

void init(int c, int t) {
    return;
}
bool search(){
    if(gans==N*(N-1))return true;
    for(int mask=0;mask<(1<<N);mask++)if(__builtin_popcount(mask)==K&&!vis.count(mask)){
        vis.insert(mask);
        for(int i=1;i<=N;i++)if((mask>>(i-1))&1)for(int j=1;j<=N;j++)if(i!=j&&((mask>>(j-1))&1)){
            if(grp[i][j])gans--;
            else gans++;
            grp[i][j]^=1;
        }
        if(search())return true;
        for(int i=1;i<=N;i++)if((mask>>(i-1))&1)for(int j=1;j<=N;j++)if(i!=j&&((mask>>(j-1))&1)){
            grp[i][j]^=1;
            if(grp[i][j])gans++;
            else gans--;
        }
        vis.erase(mask);
    }
    return false;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    report(n*(n-1)/2);
    N=n; K=k; gans=0; vis.clear();
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)grp[i][j]=0;
    for(int i=0;i<m;i++)grp[u[i]][v[i]]=grp[v[i]][u[i]]=1,gans+=2;
    if(n>8)return;
    search();
    for(auto x:vis){
        std::vector<int> y;
        for(int i=1;i<=n;i++)if((x>>(i-1))&1)y.push_back(i);
        invert(y);
    }
}
