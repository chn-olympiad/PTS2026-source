#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int Case,T;
const int N=3e4+5;
unordered_map<int,int> mp[N];
void init(int c,int t){ 
    Case=c,T=t;
}
int Query(int l,int r){
    if(mp[l].find(r)!=mp[l].end())return mp[l][r];
    // cerr<<l<<' '<<r<<endl;
    return mp[l][r]=query(l,r);
}
struct Tree{
    int l,r,val,fa;
    int ls,rs;
}tree[N<<2];
int nd,rt;
int L,R,mex;
int ans[N];
void build(int l,int r,int& p){
    p=++nd;
    tree[p].val=-1;
    tree[p].l=l,tree[p].r=r;
    if(l==r)return;
    int mid=l+r>>1;
    build(l,mid,tree[p].ls);
    tree[tree[p].ls].fa=p;
    build(mid+1,r,tree[p].rs);
    tree[tree[p].rs].fa=p;
    return;
}
bool from;
int jump(int p){
    from=0;
    // cerr<<tree[1].val<<endl;
    while(tree[p].val<=mex){
        // cerr<<p<<endl;
        if(p==tree[tree[p].fa].ls)from=0;
        else from=1;
        p=tree[p].fa;
    }
    return p;
}
int lstp;
bool chk;
void get_zero(int p){
    if(tree[p].l==tree[p].r){
        L=R=tree[p].l;
        // cerr<<tree[p].l<<endl;
        ans[0]=tree[p].l;
        mex=1;
        lstp=p;
        return;
    }
    tree[p].val=Query(tree[p].l,tree[p].r);
    if((tree[tree[p].ls].val=Query(tree[tree[p].ls].l,tree[tree[p].ls].r))==0)get_zero(tree[p].rs);
    else get_zero(tree[p].ls);
    // cerr<<tree[tree[p].ls].val<<endl;
    return;
}
void get_other(int p){
    // cerr<<p<<endl;
    if(tree[p].l>=L&&tree[p].r<=R)return;
    // if(chk)cerr<<p<<' '<<tree[p].l<<' '<<tree[p].r<<endl;
    tree[p].val=Query(min(L,tree[p].l),max(R,tree[p].r));
    if(tree[p].val<=mex)return;
    if(tree[p].l==tree[p].r){
        lstp=p;
        L=min(L,tree[p].l);
        R=max(R,tree[p].r);
        ans[mex]=tree[p].l;
        return;
    }
    if(tree[p].l<L){
        tree[tree[p].ls].val=tree[p].val;
        // if(chk)cerr<<114<<' '<<L<<' '<<R<<endl;
        get_other(tree[p].rs);
        if(tree[tree[p].rs].val<=mex)get_other(tree[p].ls);
    }
    else{
        tree[tree[p].rs].val=tree[p].val;
        get_other(tree[p].ls);
        if(tree[tree[p].ls].val<=mex)get_other(tree[p].rs);
    }
}
vector<int> perm(int n){
    for(int i=0;i<n;i++)mp[i].clear();
    mp[0][n-1]=n;
    nd=0;
    for(int i=0;i<n;i++)ans[i]=-1;
    build(0,n-1,rt);
    tree[rt].fa=0;
    get_zero(rt);
    for(int i=1;i<n;i++){
        // cerr<<i<<endl;
        if(i>=tree[lstp].val){
            int to=jump(lstp);
            // if(i==4)chk=1;
            // if(i==4){
            //     cerr<<tree[to].l<<' '<<tree[to].r<<' '<<from<<' '<<to<<' '<<lstp<<' '<<tree[to].val<<endl;
            // }
            // cerr<<endl;
            if(!from)get_other(tree[to].rs);
            else get_other(tree[to].ls);
            // if(i==4)chk=0;
        }
        
        // cerr<<endl;
        mex++;
    }
    vector<int> Ans;
    Ans.resize(n);
    set<int> s;
    for(int i=0;i<n;i++)s.insert(i);
    
    for(int i=0;i<n;i++){
        // cerr<<ans[i]<<' ';
        if(ans[i]!=-1){
            Ans[ans[i]]=i;
            s.erase(ans[i]);
        }
    }
    // cerr<<endl;
    for(int i=1,l=ans[0],r=ans[0];i<n;i++){
        if(ans[i]==-1){
            int p=*s.lower_bound(l);
            s.erase(p);
            Ans[p]=i;
        }
        else{
            l=min(l,ans[i]);r=max(r,ans[i]);
        }
    }
    return Ans;
}