#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    const int N=505;
    int t[N][N];
    for(int i=1;i<=n;++i){
        for(int j=1;j<=n;++j){
            t[i][j]=0;
        }
    }
    for(int i=0;i<m;++i){
        t[u[i]][v[i]]=1;
        t[v[i]][u[i]]=1;
    }
    if(k==2){
        report(n*(n-1)/2);
        for(int i=1;i<=n;++i){
            for(int j=i+1;j<=n;++j){
                if(t[i][j]==0){
                    invert({i,j});
                    t[i][j]=t[j][i]=1;
                }
            }
        }
        return ;
    }
    else if(k==3){
        vector<int> ans[4];
        int flg=1,res=m;
        while(flg==1){
            flg=0;
            for(int i=1;i<=n;++i){
                for(int j=i+1;j<=n;++j){
                    for(int k=j+1;k<=n;++k){
                        if(t[i][j]==0&&t[j][k]==0&&t[i][k]==0){
                            flg=1;
                            res+=3;
                            t[i][j]=t[j][i]=t[j][k]=t[k][j]=t[i][k]=t[k][i]=1;
                            ans[1].push_back(i);
                            ans[2].push_back(j);
                            ans[3].push_back(k);
                        }
                    }
                }
            }
        }
        flg=1;
        while(flg==1){
            flg=0;
            for(int i=1;i<=n;++i){
                for(int j=i+1;j<=n;++j){
                    for(int k=j+1;k<=n;++k){
                        if(t[i][j]+t[j][k]+t[i][k]==1){
                            flg=1;
                            res+=1;
                            t[i][j]=t[j][i]=(!t[i][j]);
                            t[i][k]=t[k][i]=(!t[i][k]);
                            t[j][k]=t[k][j]=(!t[j][k]);
                            ans[1].push_back(i);
                            ans[2].push_back(j);
                            ans[3].push_back(k);
                        }
                    }
                }
            }
        }
        //cout<<res<<endl;
        report(res);
        for(int i=0;i<ans[1].size();++i){
            //cout<<ans[1][i]<<ans[2][i]<<ans[3][i]<<endl;
            invert({ans[1][i],ans[2][i],ans[3][i]});
        }
        return;
    }
    report(n*(n-1)/2);
    return ;
}
