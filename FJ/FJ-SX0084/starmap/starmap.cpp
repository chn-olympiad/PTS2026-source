#include "starmap.h"
#include <bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define inf 99999999999999999
#define zls rp++
#define xcy rp++
#define IOS ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
using namespace std;
void init(int c,int t){
    return ;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
std::vector<int> v){
    int acs[505][505];memset(acs,0,sizeof acs);
    if(k==2){
        for(int i=0;i<m;i++){
            acs[u[i]][v[i]]=acs[v[i]][u[i]]=1;
        }
        int ck=n*(n-1)/2;
        report(ck);
        for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++){
            if(!acs[i][j]){
                acs[i][j]=1;
                std::vector<int>g={i,j};
                //std::cout<<g.size();
                invert(g);
            }
        }
    }
    else if(k==3){
        int ans=m;
        for(int i=0;i<m;i++){
            acs[u[i]][v[i]]=acs[v[i]][u[i]]=1;
        }
        for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)for(int ii=1;ii<=n;ii++){
            if(i==j||j==ii||i==ii)continue;
            int op=acs[i][j]+acs[i][ii]+acs[ii][j];
            if(op<=1){
                acs[i][j]=acs[j][i]=1-acs[i][j];
                acs[ii][j]=acs[j][ii]=1-acs[ii][j];
                acs[i][ii]=acs[ii][i]=1-acs[i][ii];
                ans+=(op==1?1:3);
            }
        }
        report(ans);
    }
}
