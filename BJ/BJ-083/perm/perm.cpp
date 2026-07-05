#include<bits/stdc++.h>
#include "perm.h"
#define pii pair<int,int>
#define fi first
#define sc second
#define pb push_back
using namespace std;
const int N=300000+10;
vector<int>ans;int cnt=0;
struct NODE{
    int lf,rt;
    inline void merge(int l,int r){lf=max(lf,l),rt=min(rt,r);}
    inline void merge(NODE x){lf=max(lf,x.lf),rt=min(rt,x.rt);}
    inline void merge(pii p){lf=max(lf,p.fi),rt=min(rt,p.sc);}
}ans2[N],tr[N<<2];
struct PP{
    int l,r,id;
    inline bool operator<(const PP&rhs)const{return (r-l!=rhs.r-rhs.l)?(r-l<rhs.r-rhs.l):id<rhs.id;}
}pp[N];
int testcase;map<pii,int>mp,vis;
inline int ask(int l,int r){
    //cout<<"??"<<l<<','<<r<<": "<<vis[pii(l,r)]<<endl;
    if(!vis[pii(l,r)]){cnt++;vis[pii(l,r)]=1;return mp[pii(l,r)]=query(l,r);}
    return mp[pii(l,r)];
}
int query(int l,int r);
void init(int c,int t){
    testcase=c;
}
mt19937 rng(time(0));
#define lson(u) (u<<1)
#define rson(u) (u<<1|1)
inline void pushdown(int u){tr[lson(u)].merge(tr[u]),tr[rson(u)].merge(tr[u]);}
void build(int u,int l,int r,NODE x){
    tr[u]=x;if(l==r)return;int mid=(l+r)>>1;
    build(lson(u),l,mid,x),build(rson(u),mid+1,r,x);
}
void modify(int u,int l,int r,int ql,int qr,NODE x){
    //cout<<"MODIFY:  "<<u<<": "<<l<<','<<r<<"; "<<ql<<','<<qr<<endl;
    if(ql<=l&&r<=qr){tr[u].merge(x);return;}int mid=(l+r)>>1;
    if(ql<=mid)modify(lson(u),l,mid,ql,qr,x);
    if(mid<qr)modify(rson(u),mid+1,r,ql,qr,x);
}
void buildans(int u,int l,int r){
    if(l==r){pp[l]={tr[u].lf,tr[u].rt,l};return;}
    pushdown(u);int mid=(l+r)>>1;
    buildans(lson(u),l,mid),buildans(rson(u),mid+1,r);
}

struct BCJ{
    int fa[N];
    inline void init(int x){for(int i=1;i<=x;i++)fa[i]=i;}
    inline int fd(int u){return u==fa[u]?u:fa[u]=fd(fa[u]);}
    inline void merge(int u,int v){
        u=fd(u),v=fd(v);
        fa[u]=v;
    }
}nxt;

inline bool cmp(const PP&x,const PP&y){
    if(x.r-x.l!=y.r-y.l)return x.r-x.l<y.r-y.l;
    if(x.l!=y.l)return x.l<y.l;return x.id<y.id;
}

vector<int> perm(int n){
    vis.clear();mp.clear();ans.clear();build(1,0,n-1,{0,n-1});
    int l=0,r=n-1;
    while(l<r){
        int mid=(l+r)>>1;
        if(1){
            ///check l-mid
            if(ask(l,mid)){
                /*int lst=ask(l,mid);if(lst)modify(1,0,n-1,0,lst-1,{l,mid});
                //cout<<"\top1: "<<l<<"<->"<<mid<<": "<<lst<<endl;
                for(int i=mid+1,w;i<=r;i++){
                    w=ask(l,i);if(w)modify(1,0,n-1,0,w-1,{l,i});
                    //cout<<"\t\t"<<l<<"<->"<<i<<": "<<w<<endl;
                    if(w!=lst){
                        //cout<<"\t\t\t!!!!! "<<lst<<','<<w<<endl;
                        modify(1,0,n-1,lst,w-1,{l,i});
                        modify(1,0,n-1,lst,lst,{i,i});
                    }lst=w;
                }*/
                r=mid;
            }else{
                /*int lst=ask(mid+1,r);if(lst)modify(1,0,n-1,0,lst-1,{mid+1,r});
                //cout<<"\top2: "<<mid+1<<"<->"<<r<<": "<<lst<<endl;
                for(int i=mid,w;i>=l;i--){
                    w=ask(i,r);if(w)modify(1,0,n-1,0,w-1,{i,r});
                    //cout<<"\t\t"<<i<<"<->"<<r<<": "<<w<<endl;
                    if(w!=lst){
                        //cout<<"\t\t\t!!!!! "<<lst<<','<<w<<endl;
                        modify(1,0,n-1,lst,w-1,{i,r});
                        modify(1,0,n-1,lst,lst,{i,i});
                    }lst=w;
                }*/
                l=mid+1;
            }
        }else{
            ///check mid+1-r
            if(ask(mid+1,r)){
                int lst=ask(mid+1,r);
                for(int i=mid,w;i>=l;i--){
                    w=ask(i,r);
                    if(w!=lst){
                        modify(1,0,n-1,lst,w-1,{i,r});
                        modify(1,0,n-1,lst,lst,{i,i});
                    }
                }
                l=mid+1;
            }else{
                int lst=ask(l,mid);
                for(int i=mid+1,w;i<=r;i++){
                    w=ask(l,i);
                    if(w!=lst){
                        modify(1,0,n-1,lst+1,w-1,{l,i});
                        modify(1,0,n-1,lst,lst,{i,i});
                    }
                }
                r=mid;
            }
        }
    }
    modify(1,0,n-1,0,0,{l,l});
    int tl=l,tr=r;
    for(int i=1;i<n;i=ask(tl,tr)){
            //cout<<i<<": "<<tl<<','<<tr<<": "<<ask(tl,tr)<<endl;
        if(tl!=n-1&&ask(tl,n-1)>i){
            while(tr+1<n&&ask(tl,tr+1)<=i)tr++;
            //cout<<"\t"<<ask(tl,tr+1)<<endl;
            modify(1,0,n-1,0,ask(tl,tr+1)-1,{tl,tr+1});
            tr++;modify(1,0,n-1,i,i,{tr,tr});
        }else{
            while(tl-1>=0&&ask(tl-1,tr)<=i)tl--;
            //cout<<"\t"<<ask(tl-1,tr)<<endl;
            modify(1,0,n-1,0,ask(tl-1,tr)-1,{tl-1,tr});
            tl--;modify(1,0,n-1,i,i,{tl,tl});
        }
    }
    /*buildans(1,0,n-1);sort(pp,pp+n,cmp);
    for(int i=0;i<n;i++){
        if(pp[i].r!=pp[i].l)break;
        if(pp[i].l==l)continue;
        if(pp[i+1].l==pp[i+1].r&&pp[i+1].l==pp[i].l+1)continue;
        int w=ask(min(pp[i].l,l),max(pp[i].l,l));
        modify(1,0,n-1,0,w-1,{min(pp[i].l,l),max(pp[i].l,l)});
    }*/
    buildans(1,0,n-1);sort(pp,pp+n);
    //for(int i=0;i<n;i++)cout<<pp[i].id<<":  "<<pp[i].l<<','<<pp[i].r<<endl;
    ans.clear(),nxt.init(n);for(int i=1;i<=n;i++)ans.pb(0);
    //for(int i=0;i<n;i++)ans.pb(i);return ans;
    for(int i=0;i<n;i++){
        int u=nxt.fd(pp[i].l+1);
        ans[u-1]=pp[i].id;
        nxt.fa[u]=u+1;
    }
    //cout<<"CNT="<<cnt<<endl;
    //for(int i=0;i<n;i++)cout<<ans[i]<<' ';cout<<'\n';
    return ans;
}
