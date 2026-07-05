#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int maxn=30005;
void init(int c, int t) {
}
int pre[maxn],suf[maxn];
bool used[maxn];
vector<int> perm(int n) {
    vector<int> ans;ans.resize(n);
    for(int i=0;i<n;i++) ans[i]=-1,used[i]=0;
    int pos=0;pre[n-1]=n;
    for(int i=n-2;i>=0;i--){
        pre[i]=query(0,i);
        if(!pre[i]) {pos=i+1;break;}
    }
    suf[0]=n;
    for(int i=1;i<=pos;i++) suf[i]=query(i,n-1);
    ans[pos]=0;used[0]=1;
    for(int i=pos+1;i<n;i++) if(pre[i]!=pre[i-1]) ans[i]=pre[i-1],used[ans[i]]=1;
    for(int i=pos-1;i>=0;i--) if(suf[i]!=suf[i+1]) ans[i]=suf[i+1],used[ans[i]]=1;
    int l=0,r=n-1,mi0=n,mi1=n;
    for(int i=n-1;i>=0;i--) if(!used[i]){
        while(l<pos&&ans[l]!=-1) mi0=min(mi0,ans[l++]);
        while(r>pos&&ans[r]!=-1) mi1=min(mi1,ans[r--]);
        if(r==pos||(l<pos&&mi0>mi1)) ans[l++]=i;
        else ans[r--]=i;
    }
    return ans;
}
