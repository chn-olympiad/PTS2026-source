#include "perm.h"
#include<bits/stdc++.h>
#define f(i,a,b) for(int i=(a),E##i=(b);i<=E##i;++i)
#define fr(i,a,b) for(int i=(a),E##i=(b);i>=E##i;--i)
#define fu(i,a,b) for(int i=(a),E##i=(b);i<E##i;++i)
using namespace std;
void init(int c,int t){

}
int qry(int l,int r){
    if(l==r+1)return 0;
    return query(l-1,r-1);
}
vector<int> perm(int n){
    vector<int>a(n+3),pre(n+3),suf(n+3);
    pre[0]=suf[n+1]=n;
    int z=0;
    f(i,1,n){
        pre[i]=qry(i+1,n);
        if(!pre[i]){
            z=i;
            break;
        }
    }
    fr(i,n,z+1){
        suf[i]=qry(1,i-1);
    }
    vector<bool>vis(n);
    f(i,1,z)if(pre[i]!=pre[i-1]){
        a[i]=pre[i];
        vis[a[i]]=true;
    }
    fr(i,n,z+1)if(suf[i]!=suf[i+1]){
        a[i]=suf[i];
        vis[a[i]]=true;
    }
    set<int>s;
    fu(x,0,n)if(!vis[x])s.emplace(x);
    f(i,1,z)if(pre[i]==pre[i-1]){
        auto it=s.upper_bound(pre[i]);
        assert(it!=s.end());
        a[i]=*it;
        s.erase(it);
    }
    fr(i,n,z+1)if(suf[i]==suf[i+1]){
        auto it=s.upper_bound(suf[i]);
        assert(it!=s.end());
        a[i]=*it;
        s.erase(it);
    }
    vector<int>q(n);
    f(i,1,n)q[i-1]=a[i];
    return q;
}