#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int tid,T;
#define pb push_back
#define db(x...) fprintf(stderr,x)
void init(int c, int t) {
    tid=c,T=t;
    return;
}
const int N=3e4+5;
int mx[N],ans[N],n;
bitset<N> vis;
struct node{
    int id,mx;
}p[N];
int b[N];
bool cmp(node a,node b){ return a.mx<b.mx; }
void slv(){
    if(n==1){
        ans[0]=0;
        return ;
    }
    if(n==2){
        int m=query(0,0);
        if(m==1) ans[0]=0,ans[1]=1;
        else ans[0]=1,ans[1]=0;
        return ;
    }
    for(int i=0;i<n;++i) ans[i]=mx[i]=-1,vis[i]=0;
    ans[n-1]=query(0,n-2),ans[0]=query(1,n-1);
    int lp=0,rp=n-1,lm=ans[0],rm=ans[n-1];
    while(lp+1<rp){
        // db("now l %d:%d,r %d:%d\n",lp,lm,rp,rm);
        // for(int i=0;i<=lp;++i)
        //     if(ans[i]>=0) db("%d%c",ans[i]," \n"[i==lp]);
        //     else db(">%d%c",mx[i]," \n"[i==lp]);
        // for(int i=rp;i<n;++i)
        //     if(ans[i]>=0) db("%d%c",ans[i]," \n"[i==n-1]);
        //     else db(">%d%c",mx[i]," \n"[i==n-1]);
        
        if(lm<rm){
            int u=query(0,rp-2);
            if(u<rm){
                ans[rp-1]=u,rm=u;
                --rp;
            }else{
                mx[rp-1]=u;
                --rp;
            }
        }else{
            int u=query(lp+2,n-1);
            // db("%d to %d:%d\n",lp+2,n-1,u);
            if(u<lm){
                ans[lp+1]=u,lm=u;
                ++lp;
            }else{
                mx[lp+1]=u;
                ++lp;
            }
        }
    }
    // for(int i=0;i<n;++i)
    //     if(ans[i]>=0) db("%d%c",ans[i]," \n"[i==n-1]);
    //     else db(">%d%c",mx[i]," \n"[i==n-1]);
    int x=0,y=0;
    for(int i=0;i<n;++i)
        if(mx[i]>=0) p[x++]={i,mx[i]};
    for(int i=0;i<n;++i)
        if(ans[i]>=0) vis[ans[i]]=1;
    for(int i=0;i<n;++i)
        if(!vis[i]) b[y++]=i;
    sort(p,p+x,cmp);
    for(int i=0;i<x;++i) ans[p[i].id]=b[i];
    // for(int i=0;i<n;++i) db("%d%c",ans[i]," \n"[i==n-1]);
}
vector<int> perm(int n2) {
    n=n2;
    slv();
    vector<int> a;
    for(int i=0;i<n;++i) a.pb(ans[i]);
    return a;
}
//9:37
/*
真是感动.....竟然能做出来 T1......
*/