#include "starmap.h"
#include<bits/stdc++.h>
#define re register
#define ll long long
using namespace std;
const int N=510;
int d[N],vis[N]; vector<int> e[N];
void init(int c,int t){return;}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
    for(re int i=1;i<=n;i++) d[i]=0;
    for(re int i=0;i<m;i++) d[u[i]]++;
    for(re int i=0;i<m;i++) d[v[i]]++;
    for(re int i=1;i<=n;i++) e[i].clear();
    for(re int i=0;i<m;i++) e[u[i]].push_back(v[i]);
    int ans=0,rt=0;
    for(re int i=1;i<=n;i++){
        int sum=(n-1)*(n-2)/2,cnt=0;
        for(re int j=1;j<=n;j++) vis[j]=0;
        for(auto v:e[i]) vis[v]=1;
        for(re int j=1;j<=n;j++){
            if(i==j) continue;
            int x=n-2-(d[j]-vis[j]);
            vis[j]^=(x&1); sum+=vis[j];
            if(!vis[j]) cnt++;
        } sum+=cnt/2;
        ans=max(ans,sum); if(ans==sum) rt=i;
    }
    report(ans); 
    for(re int i=1;i<=n;i++){
        if(i==rt) continue;
        for(re int j=1;j<=n;j++) vis[j]=0;
        for(auto v:e[i]) vis[v]=1; vis[i]=1;
        for(re int j=i+1;j<=n;j++){
            if(j==rt||vis[j]) continue;
            // printf("%d %d %d\n",i,j,rt);
            invert(vector<int>{i,j,rt});
            vis[i]^=1,vis[j]^=1;
        }
    }

    for(re int i=1;i<=n;i++) vis[i]=0;
    for(auto v:e[rt]) vis[v]=1; vis[rt]=1;
    for(re int i=1;i<=n;i++){
        if(i==rt) continue;
        int x=n-2-(d[i]-vis[i]);
        vis[i]^=(x&1);
    }
    vector<int> P; P.clear();
    for(re int i=1;i<=n;i++) if(!vis[i]) P.push_back(i);
    int len=P.size();
    for(re int i=0;i<len-1;i+=2)
        invert(vector<int>{P[i],P[i+1],rt});
}
