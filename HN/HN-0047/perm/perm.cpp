#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+10;
int tid;
void init(int c,int t){tid=c;}
int n,ans[N];
int pre[N],suf[N],fl[N],fr[N];
void init_pre_suf(){
    for(int i=0;i<n;i++) pre[i]=suf[i]=0;
    pre[n-1]=suf[0]=n;
    int id=n-2;
    for(;id>=0;id--){
        pre[id]=query(0,id);
        if(pre[id]==0) break;
    }
    for(id++;id>0;id--){
        suf[id]=query(id,n-1);
    }
    int l=n-1,r=0;
    for(int x=0;x<n;x++){
        while(l>=0 && suf[l]<=x) l--;
        while(r<n  && pre[r]<=x) r++;
        fl[x]=l,fr[x]=r;
    }
}
vector<int> perm(int _n){
    n=_n;
    init_pre_suf();
    vector<int> que;
    for(int x=0;x<n;x++){
        if(x==0){ans[fl[x]]=0; continue;}
        for(int i=fr[x-1]+1;i<fr[x];i++) que.push_back(i);
        for(int i=fl[x-1]-1;i>fl[x];i--) que.push_back(i);
        if(fl[x]==fl[x-1] && fr[x]==fr[x-1]){
            ans[que.back()]=x;
            que.pop_back();
        }else{
            if(fl[x]!=fl[x-1]) ans[fl[x]]=x;
            else ans[fr[x]]=x;
        }
    }
    vector<int> res;
    for(int i=0;i<n;i++) res.push_back(ans[i]);
    return res;
}
// g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static