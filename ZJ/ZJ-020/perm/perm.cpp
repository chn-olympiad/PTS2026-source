#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
void init(int c,int t){}
const int N=30005;
int b[N],vs[N];vector<int>po[N],vc,an;
vector<int> perm(int n){
    int s0=0;for(int i=0;i<n;++i)po[i].clear(),vs[i]=0;an.resize(n);vc={};
    for(int i=n-1;i;--i){
        b[i]=query(0,i-1);
        if(!b[i]){s0=i;break;}
    }
    for(int i=0;i<s0;++i)b[i]=query(i+1,n-1);
    for(int i=0;i<s0;++i)if(i==0||b[i]<b[i-1]){
        an[i]=b[i];vs[b[i]]=1;
        for(int j=i+1;j<s0&&b[j]==b[i];++j)po[b[i]].push_back(j);
    }
    for(int i=n-1;i>s0;--i)if(i==n-1||b[i]<b[i+1]){
        an[i]=b[i];vs[b[i]]=1;
        for(int j=i-1;j>s0&&b[j]==b[i];--j)po[b[i]].push_back(j);
    }
    an[s0]=0;
    for(int i=1;i<n;++i){
        for(auto j:po[i])vc.push_back(j);
        if(!vs[i])an[vc.back()]=i,vc.pop_back();
    }
    return an;
}//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static