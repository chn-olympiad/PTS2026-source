#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c,int t){return;}
vector<int>perm(int n){
    vector<int>pre,suf,ans;int pos=n-1;
    pre.resize(n),suf.resize(n);ans.resize(n);
    for(int i=0;i<n;i++)pre[i]=suf[i]=0,ans[i]=-1;
    for(int i=0;i<n-1;i++){
        pre[i]=query(i+1,n-1);
        if(!pre[i]){pos=i;break;}
    }
    for(int i=n-1;i>pos;i--){
        suf[i]=query(0,i-1);
    }
    set<int>s;for(int i=0;i<n;i++)s.insert(i);
    for(int i=0;i<n;i++)if(i==0||pre[i]!=pre[i-1])ans[i]=pre[i];
    for(int i=n-1;i>=0;i--)if(i==n-1||suf[i]!=suf[i+1])ans[i]=suf[i];
    for(int i=0;i<n;i++)if(ans[i]!=-1)s.erase(ans[i]);
    for(int i=0;i<n;i++)if(ans[i]==-1){
        int now=0;
        if(i)now=max(now,pre[i-1]);
        if(i+1<n)now=max(now,suf[i+1]);
        now=*s.lower_bound(now);
        ans[i]=now,s.erase(now);
    }
    return ans;
}
