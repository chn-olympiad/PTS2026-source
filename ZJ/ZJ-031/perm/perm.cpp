#include "perm.h"
#include<bits/stdc++.h>
#define PII pair<int,int>
#define fi first
#define se second 
#define eb emplace_back
using namespace std;
const int N=3e4+5;
int test_id,n;
bool flag[N],appear[N];
map<PII,int> mp;
int ask(int l,int r){
    if(l==0&&r==n-1) return n;
    if(mp.count({l,r})) return mp[{l,r}];
    return mp[{l,r}]=query(l,r);
}
void init(int c, int t) {
    test_id=c;
    return;
}
vector<int> perm(int nn){
    n=nn;
    vector<int> ans(n);
    for(int i=0;i<n;i++) flag[i]=appear[i]=ans[i]=0;
    mp.clear();
    int pos0=0;
    for(int i=n-2;i>=0;i--) if(ask(0,i)==0){
        pos0=i+1;
        break;
    }
    flag[pos0]=true,ans[pos0]=0,appear[0]=true;
    int now=ask(0,pos0);
    vector<int> L,R;
    for(int i=pos0+1;i<n;i++){
        int New=ask(0,i);
        if(New!=now){
            R.eb(i),flag[i]=true,ans[i]=now,appear[now]=true;
            now=New;
        }
    } 
    now=ask(pos0,n-1);
    for(int i=pos0-1;i>=0;i--){
        int New=ask(i,n-1);
        if(New!=now){
            L.eb(i),flag[i]=true,ans[i]=now,appear[now]=true;
            now=New;
        }
    }
    int szL=L.size(),szR=R.size(),i=0,j=0,l=pos0-1,r=pos0+1,limL=pos0,limR=pos0;
    for(int x=1;x<n;x++){
        if(appear[x]){
            if(i<szL&&x==ans[L[i]]) limL=L[i],++i;
            else limR=R[j],++j;
        }
        else{
            while(l>limL&&flag[l]) --l;
            while(r<limR&&flag[r]) ++r;
            if(l>limL) ans[l]=x,--l;
            else ans[r]=x,++r;
        }
    }
    return ans;
}
