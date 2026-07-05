#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N=505;
void init(int c, int t) {
    return;
}
int a[N][N];
vector<vector<int>>ans;
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {\
    memset(a,0,sizeof(a));
    ans.clear();
    for(int i=0,uu,vv;i<m;i++)
        uu=u[i],vv=v[i],a[uu][vv]=a[vv][uu]=1;
    for(int i=1;i<=n;i++){
        while(1){
            int x=-1,y=-1;
            for(int j=1;j<=n;j++)
                if(!a[i][j]&&i!=j){
                    if(x==-1)x=j;
                    else if(y==-1)y=j;
                }
            if(y!=-1){
                ans.push_back({i,x,y});
                a[x][y]^=1,a[y][x]^=1;
                a[x][i]^=1,a[i][x]^=1;
                a[y][i]^=1,a[i][y]^=1;
                continue;
            }
            if(x==-1)break;
            for(int j=1;j<=n;j++)
                if(a[i][j]&&!a[x][j]&&j!=i&&x!=j){
                    y=j;
                    break;
                }
            if(y==-1)break;
            ans.push_back({i,x,y});
            a[x][y]^=1,a[y][x]^=1;
            a[x][i]^=1,a[i][x]^=1;
            a[y][i]^=1,a[i][y]^=1;
        }
    }
    int Ans=0;
    for(int i=1;i<=n;i++)
        for(int j=1;j<i;j++)
            Ans+=a[i][j];
    report(Ans);
    for(auto i:ans)invert(i);
    return ;
}
