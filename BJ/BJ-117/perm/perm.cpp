#include "perm.h"
#include<queue>
#include<algorithm>
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
using namespace std;
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n){
    vector<int>ans(n,-1);
    vector<bool>vs(n,false);
    vector<int>qz(n),hz(n);
    int la=-1;
    rep(i,1,n-1){
        int mex=query(i,n-1);
        qz[i]=mex;
        if(mex==la){
            continue;
        }else{
            la=mex;
            vs[mex]=true;
            ans[i-1]=mex;
        }
        if(mex==0){
            break;
        }
        // cout<<mex<<"\n";
    }
    la=-1;
    for(int j=n-2;j>=0;--j){
        if(ans[j+1]==0){
            break;
        }
        int mex=query(0,j);
        hz[j]=mex;
        if(mex==la){
            continue;
        }
        if(mex==0){
            break;
        }
        la=mex;
        vs[mex]=true;
        ans[j+1]=mex;
    }
    vector<pair<int,int>>id;
    rep(i,0,n-1){
        if(ans[i]==-1){
            id.push_back({max(qz[i],hz[i]),i});
            continue;
        }
    }
    sort(id.begin(),id.end());
    reverse(id.begin(),id.end());
    queue<int>que;
    for(int i=n-1;i>=0;--i){
        if(!vs[i]){
            que.push(i);
        }
    }
    for(auto I:id){
        int i=I.second;
        ans[i]=que.front();
        que.pop();
        // cout<<i<<" "<<qz[i]<<" "<<hz[i]<<" "<<ans[i]<<"\n";
    }
    // rep(i,0,n-1){
    //     cout<<ans[i]<<" \n"[i==n-1];
    // }
    return ans;
}
