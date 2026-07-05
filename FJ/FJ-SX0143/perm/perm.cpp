#include "perm.h"
#include<bits/stdc++.h>
#define re register
#define ll long long
using namespace std;
const int N=30010;
int vis[N],a[N];
vector<int> ans;
queue<int> q;
void init(int c, int t){
    // ...
    return;
}
vector<int> perm(int n){
    ans.clear(); ans.resize(n);
    for(re int i=0;i<n;i++) ans[i]=-1;
    int x=0,u=0;
    for(re int i=n-1;i>=0;i--){
        a[i]=query(0,i);
        if(a[i]==0){x=i+1;break;}
    }
    u=a[x]; ans[x]=0; vis[0]=x;
    for(re int i=1;i<n;i++) vis[i]=-1;
    for(re int i=x+1;i<n;i++){
        int v=a[i];
        if(v!=u){
            // printf("%d %d\n",i,u);
            ans[i]=u;
            vis[u]=i; u=v;
        }
    }
    u=0; while(vis[u]) u++;
    for(re int i=x-1;i>=0;i--){
        int v=0;
        if(i==0) v=n;
        else v=query(i,n-1);
        if(v!=u){
            // printf("%d %d\n",i,u);
            ans[i]=u;
            vis[u]=i; u=v;
        }
    }
    while(!q.empty()) q.pop();
    int L=x,R=x;
    for(re int i=1;i<n;i++){
        if(vis[i]!=-1){
            while(L>vis[i]){L--; if(L!=vis[i]) q.push(L);}
            while(R<vis[i]){R++; if(R!=vis[i]) q.push(R);}
        }
        else{
            int id=q.front(); q.pop(); ans[id]=i,vis[i]=id;
        }
    }
    return ans;
}