#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
bool Fk3;
void init(int c, int t){
    Fk3=0;
    if(c>=5&&c<=7){
        Fk3=1;
    }
}
const int N=505;
vector<int>e[N];
bitset<N>edt[N];
vector<int>xodd;
void starmap(int n, int m, int k, int p, vector<int> u,vector<int> v){
    if(Fk3){
        for(int i=1;i<=n;++i){
            e[i].clear(),e[i].shrink_to_fit();
            for(int j=1;j<=n;++j){
                edt[i][j]=0;
            }
        }
        for(int i=0;i<m;++i){
            e[u[i]].push_back(v[i]);
            e[v[i]].push_back(u[i]);
            edt[u[i]][v[i]]=edt[v[i]][u[i]]=1;
        }
        xodd.clear(),xodd.shrink_to_fit();
        for(int x=1;x<=n;++x){
            if((n-1-e[x].size())&1){
                xodd.push_back(x);
            }
        }
        report((n*(n-1)>>1)-(xodd.size()>>1));
        int Y0;
        int xoddpnt=0;
        for(int x=1;x<=n;++x){
            Y0=0;
            for(int y=x+1;y<=n;++y){
                if(edt[x][y]){
                    continue;
                }
                if(!Y0){
                    Y0=y;
                }
                else{
                    invert({x,Y0,y});
                    edt[x][Y0]=edt[Y0][x]=edt[x][Y0]^1;
                    edt[x][y]=edt[y][x]=edt[x][y]^1;
                    edt[Y0][y]=edt[y][Y0]=edt[Y0][y]^1;
                    Y0=0;
                }
            }
            if(Y0){
                if(Y0!=xodd[xoddpnt+1]){
                    invert({x,Y0,xodd[xoddpnt+1]});
                    edt[x][Y0]=edt[Y0][x]=edt[x][Y0]^1;
                    edt[x][xodd[xoddpnt+1]]=edt[xodd[xoddpnt+1]][x]=edt[x][xodd[xoddpnt+1]]^1;
                    edt[Y0][xodd[xoddpnt+1]]=edt[xodd[xoddpnt+1]][Y0]=edt[Y0][xodd[xoddpnt+1]]^1;
                }
                xoddpnt+=2;
            }
        }
        return;
    }
    report(n*(n-1)>>1);
}