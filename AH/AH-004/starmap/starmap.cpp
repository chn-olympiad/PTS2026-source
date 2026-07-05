#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
int tc;
void init(int c,int t){tc=c; return;}
const int N=510;
int du[N];
bool e[N][N];
// int nn,kk;
// int lis[N],len;
// bool dfs(int u){
//     if(u>nn){
//         if(len!=kk) return 0;
//         int earn=-kk*(kk-1)/2;
//         for(int i=1;i<=len;i++)
//             for(int j=i+1;j<=len;j++)
//                 if(!e[lis[i]][lis[j]]) earn+=2;
//         if(earn>0){
//             vector<int> qry;
//             for(int i=1;i<=len;i++) qry.push_back(lis[i]);//,printf("%d ",lis[i]);
//             invert(qry);
//             for(int i=1;i<=len;i++)
//                 for(int j=1;j<=len;j++)
//                     e[lis[i]][lis[j]]^=1;
//             return 1;
//         }
//         return 0;
//     }
//     bool res=0;
//     lis[++len]=u;
//     res|=dfs(u+1);
//     len--;
//     res|=dfs(u+1);
//     return res;
// }
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v) {
    // nn=n; kk=k; len=0;
    for(int i=1;i<=n;i++) du[i]=0;
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++)
            e[i][j]=0;
    for(int i=0;i<m;i++){
        du[u[i]]++;
        du[v[i]]++;
        e[u[i]][v[i]]=e[v[i]][u[i]]=1;
    }
    if(k&1){
        int ans=n*(n-1),have=0;
        for(int i=1;i<=n;i++){
            if((n-1-du[i])&1){
                ans--;
                have=1;
            }
        }
        ans>>=1;
        int adj=ans-m;
        bool req=(k%4==1);
        if((adj&1)&&req)
            if(have) ans--;
            else ans-=3;
        report(ans);
        if(k==3){
            ans-=m;
            for(int i=1;i<=n;i++) du[i]=n-1-du[i];
            while(ans){
                for(int i=1;i<=n;i++)
                    if(du[i]>=2){
                        int x=0,y=0;
                        for(int j=1;j<=n;j++){
                            if(i==j) continue;
                            if(!e[i][j]){
                                y=x; x=j;
                                if(y) break;
                            }
                        }
                        vector<int> lis;
                        lis.push_back(i); lis.push_back(x); lis.push_back(y);
                        invert(lis);
                        ans--;
                        e[i][x]=e[i][y]=e[x][i]=e[y][i]=1;
                        du[i]-=2;
                        if(!e[x][y]) ans-=2,du[x]-=2,du[y]-=2;
                        e[x][y]^=1; e[y][x]^=1;
                    }
            }
        }
    }else{
        int x=k*(k-1)/2;
        int req=n*(n-1)/2-m;
        int ans=n*(n-1)/2;
        if((req&1)&&(!(x&1))) ans--;
        // printf("%d %d ",req,x);
        report(ans);
    }
    // if(tc<=4)
    //     while(dfs(1));
}
//11:41 [12,34] pts.