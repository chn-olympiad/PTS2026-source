#include<bits/stdc++.h>
#include "starmap.h"
#define ll long long
using namespace std;

int Case;
void init(int c,int t){
    Case=c;
}
const int N=505;
int deg[N],mp[N][N];
vector<int> G[N];
int id[N];
int out[N];
void chg(int x,int y,int z){
    if(mp[x][y])deg[x]--,deg[y]--;
    else deg[x]++,deg[y]++;
    if(mp[x][z])deg[x]--,deg[z]--;
    else deg[x]++,deg[z]++;
    if(mp[y][z])deg[y]--,deg[z]--;
    else deg[y]++,deg[z]++;
    mp[x][y]^=1,mp[x][z]^=1,mp[y][z]^=1;
    mp[y][x]^=1,mp[z][x]^=1,mp[z][y]^=1;
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> U,std::vector<int> V){
    for(int i=1;i<=n;i++)deg[i]=0;
    for(int i=1;i<=m;i++){
        mp[U[i-1]][V[i-1]]=mp[V[i-1]][U[i-1]]=1;
        deg[U[i-1]]++,deg[V[i-1]]++;
        G[U[i-1]].push_back(V[i-1]);
        G[V[i-1]].push_back(U[i-1]);
    }
    if(Case>=5&&Case<=7){
        int ans=0;
        int n1=n-1,n2=n-1;
        if((n-1)%2==1)n2--;
        else n1--;
        for(int i=1;i<=n;i++){
            out[i]=0;
            if(deg[i]&1){
                ans+=n1;
            }
            else{
                ans+=n2;
            }
        }
        ans=ans/2;
        report(ans);
        for(int i=1;i<=n;i++)id[i]=i;
        sort(id+1,id+n+1,[&](int x,int y){
            return deg[x]<deg[y];
        });
        for(int i=1;i<=n;i++){
            vector<int> res;
            for(int j=i+1;j<=n;j++){
                if(!mp[id[i]][id[j]])res.push_back(id[j]);
            }
            if(res.size()%2==1){
                sort(res.begin(),res.end(),[&](int x,int y){
                    return deg[x]%2<deg[y]%2||(deg[x]%2==deg[y]%2&&out[x]>out[y]);
                });
                out[res.back()]++;
                res.pop_back();
            }
            for(int p=0;p<(int)res.size();p+=2){
                invert({id[i],res[p],res[p+1]});
                chg(id[i],res[p],res[p+1]);
            }
            sort(id+i+1,id+n+1,[&](int x,int y){
                return deg[x]<deg[y];
            });
        }
    }
    return;
}
//g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static