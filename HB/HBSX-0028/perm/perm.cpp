#include "perm.h"
#include <bits/stdc++.h>


void init(int c, int t) {
    return;
}
int qry(int l,int r){
    if(l>r) return 0;
    else return query(l,r);
}
std::vector<int> perm(int n) {
    using namespace std;
    if(n==1){
        return vector<int>{0};
    }
    if(n==2){
        if(query(0,0)==1){
            return vector<int>{0,1};
        }else{
            return vector<int>{1,0};
        }
    }
    vector<int> ans;
    ans.resize(n,-1);
    vector<int> vis;
    vector<pair<int,int> > tof;
    vis.resize(n,0);
    int zp=0;
    for(int i=n-2;;i--){
        int mex=qry(0,i);
        if(!vis[mex]){
            ans[i+1]=mex;
            vis[mex]=1;
        }else{
            tof.emplace_back(mex,i+1);
            // cerr<<i+1<<" "<<mex<<endl;
        }
        if(mex==0){
            zp=i+1;
            break;
        }
    }
    // cerr<<"zp:"<<zp<<endl;
    // fill(vis.begin(),vis.end(),0);
    for(int i=1;i<=zp;i++){
        int mex=qry(i,n-1);
        if(!vis[mex]){
            ans[i-1]=mex;
            vis[mex]=1;
        }else{
            tof.emplace_back(mex,i-1);
            // cerr<<i-1<<" "<<mex<<endl;
        }
        if(mex==0) break;
    }
    sort(tof.begin(),tof.end(),greater<pair<int,int> >());
    int cnt=n-1;
    for(auto y:tof){
        while(vis[cnt]) cnt--;
        vis[cnt]=1;
        ans[y.second]=cnt;
    }
    return ans;
}

