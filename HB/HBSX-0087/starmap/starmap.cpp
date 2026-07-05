#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
#define int long long
int c,t,ans=0,n,k,p,step;
map<pair<int,int>,bool>state;
void init(int cc,int tt){c=cc,t=tt;}
int cal(int x){
    int res=0;
    while(x){
        res+=x&1;
        x>>=1;
    }return res;
}
void dfs(int x,int lst){
    int r=rand()%(n-k)+n-k;
    if(x>r)return;step++;
    ans=max(ans,lst);
    for(int i=0;i<(1<<n);i++){
        if(cal(i)!=k)continue;
        int val=lst;
        for(int l=0;l<n;l++)for(int r=l+1;r<n;r++)
            if(((i>>l)&1)&&((i>>r)&1)){
                state[make_pair(l,r)]=!state[make_pair(l,r)];
                if(state[make_pair(l,r)]==0)val--;
                else val++;
            }
        if(val<lst-n/2)continue;
        dfs(x+1,val);
    }
}
int starmap(int nn,int m,int kk,int pp,std::vector<int>u,std::vector<int>v){
    srand((unsigned long long)(time(0)));
    step=0,ans=0;n=nn;k=kk;p=pp;int cnt=0;state.clear();
    for(int i=0;i<u.size()&&i<v.size();i++)state[make_pair(min(u[i]-1,v[i]-1),max(v[i]-1,u[i]-1))]=1,cnt++;
    dfs(1,cnt);
    return ans;
}
