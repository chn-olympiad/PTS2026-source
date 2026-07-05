#include "starmap.h"
void init(int c, int t) {
    return;
}
const int N=505;
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    report(n*(n-1)/2 - ((n*(n-1)/2 - u.size())%(k*(k-1)/2)));
    int g[N][N]={};
    for(int i=0;i<u.size();i++){
        g[u[i]][v[i]]=g[v[i]][u[i]]=1;
    }
    for(int i=1;i<=n;i++){
        int cnt=0;
        std::vector<int> tmp;
        for(int j=i+1;j<=n;j++){
            if(!g[i][j])cnt++,tmp.push_back(j);
        }
        int x=0;
        while(cnt>=k){
            std::vector<int> res;
            res.push_back(i);
            for(int xx=0;xx<k-1;xx++,x++){
                res.push_back(tmp[x]);
                for(int y=x+1;y<=x+k-1;y++){
                    g[tmp[x]][tmp[y]]=g[tmp[y]][tmp[x]]=1;
                }
            }
            invert(res);
            cnt-=k;
        }
    }
}
