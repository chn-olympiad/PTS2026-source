#include "perm.h"
#include <bits/stdc++.h>
void init(int c, int t) {
    return;
}
int mnR[30005],mnL[30005];
std::vector<int> perm(int n) {
    // std::memset(mnR,63,sizeof(mnR));
    // std::memset(mnL,63,sizeof(mnL));
    std::vector<int>ans(n);
    for(int i=0;i<n;i++)ans[i]=-1;
    int L=0,R=n-1,lstL=0,lstR=n-1,lstAns=n;
    std::vector<int>ord;
    bool isA=0;
    if(query(0,0)==1)isA=1;
    while(L!=R){
        int ans1=-1,ans2=-1;
        // int sj1=std::min(mnR[R],mnL[L+1]),sj2=std::min(mnL[L],mnR[R-1]);
        // std::cout<<sj1<<' '<<sj2<<'\n';
        // std::cout<<L<<' '<<R<<'\n';
        if(!isA)ans1=query(L+1,R);
        ans2=query(L,R-1);
        // std::cout<<ans1<<' '<<ans2<<'\n';
        // if(ans1!=-1)mnL[L+1]=std::min(mnL[L+1],ans1),mnR[R]=std::min(mnR[R],ans1);
        // if(ans2!=-1)mnL[L]=std::min(mnL[L],ans2),mnR[R-1]=std::min(mnR[R-1],ans2);
        if(ans1>ans2){ord.push_back(L);L++;}
        else{ord.push_back(R);R--;}
        int nxtans=(ans1>ans2?ans1:ans2);
        if(nxtans<lstAns){
            if(ans1>ans2)ans[L-1]=ans1;
            else ans[R+1]=ans2;
        }
        lstAns=nxtans;
    }
    ans[L]=0;
    ord.push_back(L);
    std::vector<int>ord1;
    for(int i:ord)if(ans[i]==-1)ord1.push_back(i);
    ord=ord1;
    std::vector<int>vis(n);
    for(int i=0;i<n;i++)if(ans[i]!=-1)vis[ans[i]]=1;
    int ind_ord=ord.size()-1;
    for(int i=0;i<n;i++)if(!vis[i]){
        ans[ord[ind_ord]]=i;
        ind_ord--;
    }
    // for(int i=0;i<n;i++)std::cout<<ans[i]<<' ';std::cout<<'\n';
    return ans;
}
