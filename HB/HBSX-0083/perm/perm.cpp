#include<algorithm>
#include "perm.h"
void init(int c,int t){
    return;
}
std::vector<int> perm(int n){
    int pos,pre=n;
    std::vector<int> ans(n,0),vis(n,0);
    std::vector<std::pair<int,int>> a;
    for(int i=0;i<n;i++){
        int x=query(i+1,n-1);
        if(x==pre) a.push_back({pre,i});
        else{
            pre=x,ans[i]=x,vis[x]=1;
            if(!x){
                pos=i;
                break;
            }
        }
    }
    pre=n;
    for(int i=n-1;i>pos;i--){
        int x=query(0,i-1);
        if(x==pre) a.push_back({pre,i});
        else pre=x,ans[i]=x,vis[x]=1;
    }
    sort(a.begin(),a.end());
    pos=n-1;
    for(int p=a.size()-1;p>=0;p--){
        int x=a[p].second;
        while(vis[pos]) pos--;
        ans[x]=pos,vis[pos]=1;
    }
    return ans;
}
