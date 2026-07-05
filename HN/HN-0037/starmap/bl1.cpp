#include<bits/stdc++.h>
using namespace std;
#include "starmap.h"
void init(int c,int t){
    return ;
}
const int maxn = 514;
unsigned long long mp[maxn][maxn];
mt19937_64 rd(114514);
map<unsigned long long,int> cnt0,cnt1;
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++) mp[i][j]=0;
    }
    for(int S=0;S<(1<<n);S++){
        int cnt=0;
        for(int i=0;i<n;i++){
            if((1<<i)&S) cnt++;
        }
        if(cnt==k){
            unsigned long long c=rd();
            for(int i=0;i<n;i++){
                for(int j=i+1;j<n;j++){
                    if(!((1<<i)&S)){
                        if(!((1<<j)&S)){
                            mp[i+1][j+1]^=c;
                        }
                    }
                }
            }
        }
    }
    cnt0.clear(),cnt1.clear();
    set<unsigned long long> S;
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            cnt0[mp[i][j]]++;
            S.insert(mp[i][j]);
        }
    }
    for(int i=0;i<m;i++){
        cnt0[mp[u[i]][v[i]]]--;
        cnt1[mp[u[i]][v[i]]]++;
    }
    int res=0;
    for(unsigned long long x:S){
        res+=max(cnt0[x],cnt1[x]);
    }
    report(res);
    return ;
}