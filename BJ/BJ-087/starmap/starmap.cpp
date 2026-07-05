#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
int Cc;
void init(int c, int t){
    Cc=c;
}
bool mp[505][505];
void starmap(int n, int m, int k, int p, std::vector<int> u,
std::vector<int> v){
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++)mp[i][j]=0;
    vector<int> C; vector<vector<int>> anss;int ans=m*2;
    for(int i=0;i<m;i++) mp[u[i]][v[i]]=mp[v[i]][u[i]]=1;
    if(Cc<=4){
        for(int i=0;i<(1<<n);i++){
            int cnt=0;
            for(int j=1;j<=n;j++) cnt+=((i>>j-1)&1);
            if(cnt==k) C.push_back(i);
        }
        for(int i=1;i<=p;i++){
        int maxn=0,maxid=0;for(auto P:C){
            vector<int> vv;
            for(int j=1;j<=n;j++) if((P>>j-1)&1) vv.push_back(j);
            int cnt=0;
            for(auto p1:vv) for(auto p2:vv) if(p1!=p2&&!mp[p1][p2]) cnt++;
            if(cnt>maxn) maxn=cnt,maxid=P;
        }
        if(maxn<k*(k-1)/2) break;
            vector<int> vv;//printf("%d\n",maxn);
            for(int j=1;j<=n;j++) if((maxid>>j-1)&1) vv.push_back(j);//printf("%d ",j);printf("\n");
            for(auto p1:vv) for(auto p2:vv) if(p1!=p2) mp[p1][p2]^=1;
            ans+=(maxn-k*(k-1)/2)*2;
            anss.push_back(vv);
        }
        report(ans/2);
        for(auto p:anss) invert(p);
    }
}
