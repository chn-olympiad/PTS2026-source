#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
int C,T;
void init(int c, int t) {
    C=c;
    T=t;
    return;
}
bitset<505>bi[505],bj[505];//小前大后
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v){
    for(int i=1;i<=n;i++){
        bi[i]=0;
    }for(int i=0;i<u.size();i++){
        bi[u[i]][v[i]]=1;
    }
    if(k==2){
        report((n-1)*n/2);
        for(int i=1;i<n;i++){
            for(int j=i+1;j<=n;j++){
                if(!bi[i][j]){
                    invert({i,j});
                }
            }
        }
    }else if(k==3){
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                bj[i][j]=bi[i][j];
            }
        }for(int i=2;i<n;i++){
            for(int j=i+1;j<=n;j++){
                if(!bj[i][j]){
                    bj[1][j]=!bj[1][j];
                    bj[1][i]=!bj[1][i];
                    bj[i][j]=!bj[i][j];
                }
            }
        }
        for(int i=2;i<n;i++){
            if(!bj[1][i]){
                for(int j=i+1;j<=n;j++){
                    if(!bj[1][j]){
                        bj[1][j]=!bj[1][j];
                        bj[1][i]=!bj[1][i];
                        bj[i][j]=!bj[i][j];
                        break;
                    }
                }
            }
        }
        int sum=0;
        for(int i=1;i<n;i++){
            for(int j=i+1;j<=n;j++){
                if(bj[i][j]){
                    sum++;
                }
            }
        }report(sum);
        for(int i=2;i<n;i++){
            for(int j=i+1;j<=n;j++){
                if(bj[i][j]!=bi[i][j]){
                    invert({1,i,j});
                }
            }
        }
    }else {
        int sumg=0;
        int lsum[505]={};
        int suml[505]={};
        for(int i=k-1;i<n;i++){
            for(int j=1;j<k-1;j++){
                if(bi[i][j])suml[i]++;
            }
        }
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                bj[i][j]=bi[i][j];
            }
        }for(int i=k-1;i<n;i++){
            for(int j=i+1;j<=n;j++){
                if(!bj[i][j]){
                    sumg++;
                    lsum[i]++;
                    lsum[j]++;
                    bj[i][j]=1;
                }
            }
        }report(n*(n-1)/2);for(int i=k-1;i<n;i++){
            for(int j=i+1;j<=n;j++){
                if(!bj[i][j]){
                    vector<int>x;
                    x.clear();
                    for(int i=1;i<k-1;i++){
                        x.push_back(i);
                    }x.push_back(i);
                    x.push_back(j);
                }
            }
        }
    }
    return ;
}
//TeamA$2026SX_Day2*AC~