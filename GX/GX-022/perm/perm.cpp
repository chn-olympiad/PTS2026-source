#include <bits/stdc++.h>
#include "perm.h"
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    int N=n;
    std::vector<int>ans;
    int s[30010];
    int l=0,r=N-1,zr=0;
    while(l<=r)
    {
        int mid=(l+r)/2;
        //printf("%d %d %d\n",l,r,mid);
        if(query(l,mid)>0)
        {
            zr=mid;
            r=mid-1;
        }
        else l=mid+1;
    }
    s[zr]=0;
    //printf("\n\n\n");
    //printf("%d\n",N);
    int vis[30010];
    memset(vis,0,sizeof(vis));
    std::stack<int>q;
    for(int i=1;i<N;i++) q.push(i);
    for(int i=0,j=N-1;1;)
    {
        if(i<zr)
        {
            int u=query(i+1,N-1);
            //printf("%d %d %d\n",i+1,N-1,u);
            while(vis[u]) {u=q.top();q.pop();}
            vis[u]=1;
            s[i++]=u;
        }
        if(j>zr)
        {
            int v=query(0,j-1);
            //printf("%d %d %d\n",0,j-1,v);
            while(vis[v]) {v=q.top();q.pop();}
            vis[v]=1;
            s[j--]=v;
        }
        if(j==zr&&i==zr) break;
    }
    while(!q.empty()) q.pop();
    for(int i=0;i<=N-1;i++)
    {
        //printf("%d ",s[i]);
        ans.push_back(s[i]);
    }
    //printf("\n");
    return ans;
}
