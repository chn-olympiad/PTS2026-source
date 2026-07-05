#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t){
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
    return;
}
vector<int> perm(int n){
    vector<int> ans;
    ans.clear();
    for(int i=0;i<n;i++){
        ans.push_back(0);
    }
    int pre=2e9;
    for(int i=n-2;i>=0;i--){
        int tmp=query(0,i);
        if(tmp<pre){
            ans[i+1]=tmp;
        }
        pre=tmp;
    }
    pre=2e9;
    for(int i=1;i<=n-1;i++){
        int tmp=query(i,n-1);
        if(tmp<pre){
            ans[i-1]=tmp;
        }
        pre=tmp;
    }
    return ans;
}
