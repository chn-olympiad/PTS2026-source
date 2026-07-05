#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
vector<int> a;
int val[110][110];
bool h[110];
void init(int c, int t) {
    return;
}
inline int ask(int l,int r)
{
    int b[110]={0};
    for(int i=l;i<=r;i++)
        b[i]=a[i];
    sort(b+l,b+r+1);
    for(int i=l;i<=r;i++)
        if(b[i]!=i-l)return i-l;
    return r-l+1;
}
inline bool dfs(int n,int p)
{
    if(p==n+1){
        for(int l=1;l<=n;l++)
          for(int r=l;r<=n;r++)
            if(ask(l-1,r-1)!=val[l][r])return 0;
        return 1;
    }
    for(int i=0;i<n;i++)
      if(!h[i]){
        a.push_back(i);
        h[i]=1;
        if(dfs(n,p+1))return 1;
        h[i]=0;
        a.pop_back();
      }
    return 0;
}
vector<int> perm(int n) {
    freopen("perm.in","r",stdin);
    freopen("perm.out","w",stdout);
    a.clear();
    memset(h,0,sizeof(h));
    for(int l=1;l<=n;l++)
        for(int r=l;r<=n;r++)
          val[l][r]=query(l-1,r-1);
    dfs(n,1);
    return a;
}
