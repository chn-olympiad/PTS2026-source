#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int c;
void init(int c,int T){
    ::c=c;
    return;
}
const int N=30009;
int ans[N];
map<pair<int,int>,int> mp;
int n;
inline int ask(int l,int r){
    if(mp.find(make_pair(l,r))!=mp.end()){
        return mp[make_pair(l,r)];
    }
    int res=query(l-1,r-1);
    return mp[make_pair(l,r)]=res;
}
void solve(int l,int r){
    if(l==r){
        ans[l]=0;
        return;
    }
    int mid=(l+r)/2;
    int cur=ask(l,mid);
    if(cur!=0){
        for(int i=mid+1;i<=r;i++){
            int now=ask(1,i);
            int pre=ask(1,i-1);
            if(now!=pre){
                ans[i]=pre;
            }
        }
        solve(l,mid);
    }
    else{
        for(int i=l;i<=mid;i++){
            int now=ask(i,n);
            int pre=ask(i+1,n);
            if(now!=pre){
                ans[i]=pre;
            }
        }
        solve(mid+1,r);
    }
}

int q[N];
struct Node{
    int l,r,vl,vr;
};
vector<Node> to;
inline void ins(int l,int r,int vl,int vr){
    if(l>r||vl>vr) return;
    to.push_back((Node){l,r,vl,vr});
    // cout<<l<<" "<<r<<" "<<vl<<" "<<vr<<endl;
}


void clear(){
    mp.clear();
    for(int i=1;i<=n;i++) ans[i]=-1;
    for(int i=0;i<=n+1;i++) q[i]=0;
    to.clear();
}


vector<int> perm(int n){
    ::n=n;
    clear();
    solve(1,n);
    if(c==11||c==12){
        vector<int> res;
        res.resize(n,0);
        set<int> s;
        for(int i=0;i<n;i++) s.insert(i);
        for(int i=1;i<=n;i++){
            if(ans[i]!=-1) s.erase(ans[i]);
        }
        for(int i=1;i<=n;i++){
            if(ans[i]!=-1){
                res[i-1]=ans[i];
            }
            else{
                res[i-1]=*s.begin();
                s.erase(s.begin());
            }
        }
        return res;
    }
    vector<int> res;
    res.resize(n,0);
    int tot=0,pos0=0;
    for(int i=1;i<=n;i++){
        if(ans[i]!=-1) q[++tot]=i;
        if(ans[i]==0) pos0=tot;
    }
    q[0]=0,q[tot+1]=n+1;
    int l=pos0,r=pos0,curmex=1;
    while(1){
        if(l==1&&r==tot) break;
        // try right
        if((r!=tot&&l!=1&&ans[q[r+1]]<ans[q[l-1]])||(l==1)){
            int x=ask(q[l],q[r+1]);
            int pre=ask(q[l],q[r]);
            ins(q[l],q[r+1],pre+1,x-1);
            r++;
        } // try left
        else{
            int x=ask(q[l-1],q[r]);
            int pre=ask(q[l],q[r]);
            ins(q[l-1],q[r],pre+1,x-1);
            l--;
        }
        // cnt++;
    }

    set<int> tmp;
    for(int i=1;i<=n;i++){
        if(ans[i]==-1) tmp.insert(i);
    }
    auto cmp=[&](Node a,Node b){
        return a.r-a.l+1<b.r-b.l+1;
    };
    sort(to.begin(),to.end(),cmp);
    
    for(Node cur:to){
        auto it=tmp.lower_bound(cur.l);
        int val=cur.vl;
        vector<int> ttt;
        for(;it!=tmp.end();it++){
            if(*it>cur.r) break;
            ans[*it]=val;
            ttt.emplace_back(*it);
            val++;
            if(val>cur.vr) break;
        }
        for(int u:ttt) tmp.erase(u);
    }
    set<int> s;
    for(int i=0;i<n;i++) s.insert(i);
    for(int i=1;i<=n;i++){
        if(ans[i]!=-1) s.erase(ans[i]);
    }

    for(int i=1;i<=n;i++){
        if(ans[i]!=-1){
            res[i-1]=ans[i];
        }
        else{
            res[i-1]=*s.begin();
            s.erase(s.begin());
        }
    }
    return res;
}