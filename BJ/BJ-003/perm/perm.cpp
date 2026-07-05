#include"perm.h"
void init(int c,int t){
    return;
}
#include<bits/stdc++.h>
using namespace std;
vector<int>perm(int n){
    vector<int>p(n),s(n);
    p[n-1]=0,s[0]=0;
    bool flag=1;
    for(int i=1;i<n;++i)
        if(flag){
            p[i-1]=query(i,n-1);
            if(p[i-1])s[i]=0;
            else{flag=0,s[i]=query(0,i-1);}
        }else s[i]=query(0,i-1);
    vector<int>a(n,-1);
    a[0]=p[0];
    for(int i=1;i<n;++i)if(p[i]<p[i-1])a[i]=p[i];
    a[n-1]=s[n-1];
    for(int i=n-1;i--;)if(s[i]<s[i+1])a[i]=s[i];
    vector<bool>vis(n);
    vector<pair<int,int>>cand;
    for(int i=0;i<n;++i)
        if(a[i]<0)cand.emplace_back(max(p[i],s[i]),i);
        else vis[a[i]]=1;
    sort(cand.begin(),cand.end());
    auto it=cand.begin();
    for(int i=0;i<n;++i)if(!vis[i])a[(it++)->second]=i;
    return a;
}