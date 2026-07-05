#include "perm.h"
#include <set>

void init(int c,int t){
    return;
}
std::vector<int> perm(int n){
    std::vector<int> pre(n),suf(n),ans(n),low(n),flag(n); std::set<int>st;
    for(int i=0;i<n;i++)pre[i]=query(0,i),suf[i]=query(i,n-1),ans[i]=-1,low[i]=0,flag[i]=1;
    if(pre[0])ans[0]=0,flag[0]=0; if(suf[n-1])ans[n-1]=0,flag[0]=0;
    for(int i=1;i<n;i++)if(pre[i]^pre[i-1])ans[i]=pre[i-1],flag[pre[i-1]]=0;else low[i]=pre[i];
    for(int i=n-2;~i;i--)if(suf[i]^suf[i+1])ans[i]=suf[i+1],flag[suf[i+1]]=0;else low[i]=std::max(low[i],suf[i]);
    for(int i=0;i<n;i++)if(flag[i])st.insert(i);
    for(int i=0;i<n;i++)if(ans[i]==-1){
        ans[i]=*st.lower_bound(low[i]);
        st.erase(st.lower_bound(low[i]));
    }
    return ans;
}
