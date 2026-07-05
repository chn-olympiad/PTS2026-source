#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
#define rep(i,l,r) for(int i=(l);i<=(r);i++)
#define per(i,r,l) for(int i=(r);i>=(l);i--)
int ans[31114],pre[31114],tot,px;
bool vis[31114];
pair<int,int>a[31114];
void init(int c, int t) {
    return;
}
bool comp(pair<int,int>x,pair<int,int>y){
    if(x.first!=y.first)return x.first<y.first;
    return abs(x.second-px)<abs(y.second-px);
}
std::vector<int> perm(int n) {
    rep(i,0,n)vis[i]=0,ans[i]=-1,pre[i]=0;
    px=0;
    pre[n]=n;
    per(i,n-1,1){
        pre[i]=query(0,i-1);
        if(!pre[i]){px=i;break;}
    }
    px++;
    per(i,px-1,2){
        pre[i]=query(i-1,n-1);
    }
    if(px!=1)
    pre[1]=n;
    ans[px]=0;
    vis[0]=1;
    int prel=pre[px];
    rep(i,px+1,n){if(pre[i]!=pre[i-1]){ans[i]=pre[i-1];vis[pre[i-1]]=1;}}
    pre[px]=query(px-1,n-1);
    int prer=pre[px];
    per(i,px-1,1){if(pre[i]!=pre[i+1]){ans[i]=pre[i+1];vis[pre[i+1]]=1;}}
    tot=0;
    rep(i,1,n){if(ans[i]==-1){tot++;a[tot]={pre[i],i};}}
    sort(a+1,a+tot+1,comp);
    int nw=0;
    rep(i,1,tot){
        while(vis[nw])nw++;
        ans[a[i].second]=nw;
        vis[nw]=1;
    }
    vector<int>Ans;Ans.clear();
    rep(i,1,n){Ans.push_back(ans[i]);}
    return Ans;
}
