#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    vector<int>ans(n,-1);
    int la=n;
    int fp=-1;
    for(int i=0;i<n;i++){
        int w=i==n-1?0:query(i+1,n-1);
        // cerr<<w<<'\n';
        if(w!=la){
            ans[i]=w;
            la=w;
            if(w==0){
                fp=i;
                break;
            }
        }
    }
    assert(fp!=-1);
    la=n;
    for(int i=n-1;i>fp;i--){
        int w=query(0,i-1);
        if(w!=la){
            ans[i]=w;
            la=w;
        }
    }
    vector<int>pc(n,-1);
    for(int i=0;i<n;i++)if(ans[i]!=-1)pc[ans[i]]=i;
    int ll=pc[0],rr=pc[0];
    queue<int>s;
    for(int i=1;i<n;i++){
        if(pc[i]!=-1){
            while(ll>pc[i]){
                ll--;
                if(ans[ll]==-1)s.push(ll);
            }
            while(rr<pc[i]){
                rr++;
                if(ans[rr]==-1)s.push(rr);
            }
        }else{
            ans[s.front()]=i;
            s.pop();
        }
    }
    return ans;
}
