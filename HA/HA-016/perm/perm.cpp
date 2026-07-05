#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
void init(int c,int t){
    return;
}
inline int ask(int l,int r) {return query(l-1,r-1);}
const int N=3e4+5;
int pre[N],suf[N];
int pos[N];
int a[N];
vector<int> perm(int n){
    for(int i=0;i<n;i++) pos[i]=-1,a[i]=-1;
    for(int i=0;i<n;i++) pre[i]=ask(i+1,n);
    pre[n]=0;
    for(int i=n+1;i>=2;i--) suf[i]=ask(1,i-1);
    suf[1]=0;
    for(int i=1;i<=n;i++){
        if(pre[i]!=pre[i-1]) a[i]=pre[i],pos[pre[i]]=i;
    }
    for(int i=n;i>=1;i--){
        if(suf[i]!=suf[i+1]) a[i]=suf[i],pos[suf[i]]=i;
    }
    int l=pos[0],r=pos[1];
    if(l>r) swap(l,r);
    set<int> S;
    for(int i=1;i<=n;i++) if(a[i]==-1) S.insert(i);
    for(int i=2;i<n;i++){
        if(pos[i]!=-1){
            l=min(l,pos[i]);
            r=max(r,pos[i]);
            continue;
        }
        auto it=S.lower_bound(l);
        a[*it]=i;
        S.erase(it);
    }
    // for(int i=1;i<=n;i++) cerr<<a[i]<<' '; cerr<<endl;
    vector<int> res;
    for(int i=1;i<=n;i++) res.push_back(a[i]);
    return res;
}