#include "starmap.h"

void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    int smap[n+5][n+5]={0};
    for(int i=0;i<m;i++) smap[u[i]][v[i]]=1,smap[v[i]][u[i]]=1;
    int cnt=0,bearmax=0;
    vector<int> ansv[12505];
    while(cnt<p){
        for(int i=1;i<=n-2;i++){
            for(int j=i+1;j<=n-1;j++){
                for(int l=j+1;l<=n;l++){
                    if(smap[i][j]+smap[i][l]+smap[j][l]==bearmax){
                        smap[i][j]=1-smap[i][j];                                    
                        smap[j][l]=1-smap[j][l];            
                        smap[i][l]=1-smap[i][l];
                        ansv[cnt].push_back(i);
                        ansv[cnt].push_back(j);
                        ansv[cnt].push_back(l);
                        cnt++;
                    }
                }
            }
        }
        if(bearmax==0) bearmax++;
        else if(bearmax==1) break;
    }
    int anscnt=0;
    for(int i=1;i<=n-1;i++) for(int j=i+1;j<=n;j++) if(smap[i][j]) anscnt++;
    report(anscnt);
    for(int i=;i<cnt;i++){
        invert(std::vector<int>{ansv[i][0],ansv[i][1],ansv[i][2]});
    }
    //report(6);
    //invert(std::vector<int>{1, 3});
    //invert(std::vector<int>{1, 4});
    //invert(std::vector<int>{2, 4});
    //invert(std::vector<int>{3, 4});
}