#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=8,M=28,inf=5e8;
int n,m,k,s,p,chg[1<<N],S,MS,sum[1<<N];
bitset<1<<M>v;
unordered_map<int,int>lst;
vector<int>countk;
void init(int c,int t){
    return ;
}
queue<pair<int,int>>q;
int count(int x){
    int s=0;
    while(x) s++,x-=(x&-x);
    return s;
}
int bfs(){
    int ans=0;
    q.push(make_pair(s,0));
    v.reset();
    lst.clear();
    while(!q.empty()){
        int x=q.front().first,dis=q.front().second;
        q.pop();
        if(dis>p) break ;
        if(count(x)>count(ans)) ans=x;
        for(int i:countk){
            int nxt=x^chg[i];
            if(!v[nxt]){
                lst[nxt]=i;
                v[nxt]=1;
                q.push(make_pair(nxt,dis+1));
            }
        }
    }
    while(!q.empty()) q.pop();
    return ans;
}
void Ans(int x){
    if(x==s) return ;
    Ans(x^chg[lst[x]]);
    vector<int>ans;
    for(int i=0;i<n;i++)
        if(lst[x]&(1<<i)) ans.push_back(i+1);
    invert(ans);
}
int id(int x,int y){
    return (n+x)*(n-x-1)/2+y;
}
void starmap(int N,int M,int K,int P,vector<int>u,vector<int>v){
    n=N,m=M,k=K,p=P;
    S=1<<n,MS=1<<(n*(n-1)/2),s=0;
    countk.clear();
    for(int i=0;i<m;i++){
        if(u[i]<v[i]) swap(u[i],v[i]);
        s|=(1<<id(u[i]-1,v[i]-1));
    }
    for(int i=0;i<S;i++){
        int beg=-1;
        for(int j=0;j<n;j++){
            if(!(i&(1<<j))) continue ;
            if(beg<0){
                chg[i]=chg[i-(1<<j)];
                sum[i]=sum[i-(1<<j)]+1;
                beg=j;
            }
            else chg[i]|=(1<<id(j,beg));
        }
        if(sum[i]==k) countk.push_back(i);
    }
    int ans=bfs();
    report(count(ans));
    Ans(ans);
}