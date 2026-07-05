#include<bits/stdc++.h>
#include"perm.h"
#define ll long long
#define pii pair<int,int>
#define forto(i,a,b) for(int i(a),_##i(b);i<=_##i;i++)
#define forbk(i,a,b) for(int i(a),_##i(b);i>=_##i;i--)
#define forv(i,a) for(int i(0),_##i(a);i<_##i;i++)
#define il inline
#define mkp make_pair
#define eb emplace_back
using namespace std;

void init(int c, int t){
    return;
}
std::vector<int>perm(int n){
    vector<int>pos;pos.resize(n,-1);
    int x=0,y=n-1,cur=n,dw=-1,rt=-1;
    while(x<y){
        if(dw==-1)dw=query(x,y-1);
        if(rt==-1)rt=query(x+1,y);
        // cerr<<x<<','<<y<<' '<<dw<<' '<<rt<<'\n';
        if(dw>=rt){
            if(cur!=dw)pos[dw]=y;
            cur=dw,y--,dw=-1;
        }else{
            if(cur!=rt)pos[rt]=x;
            cur=rt,x++,rt=-1;
        }
    }
    pos[0]=x;
    // for(int i:pos)cerr<<i<<' ';cerr<<'\n';
    vector<int>a;a.resize(n);
    int l=pos[0],r=pos[0];
    set<int>p;
    forv(i,n)p.insert(i);
    forv(i,n){
        if(pos[i]==-1){
            set<int>::iterator it=p.lower_bound(l);
            a[*it]=i,p.erase(it);
        }else{
            a[pos[i]]=i,p.erase(pos[i]);
            l=min(l,pos[i]),r=max(r,pos[i]);
        }
    }
    // forv(i,n)cerr<<a[i]<<' ';cerr<<'\n';
    return a;
}
/*
4 2 3 5 0 1

6 6 4 2 2 2 0
5 1 1 1 1 1
4 0 0 0 0
3 0 0 0
2 0 0
1 0
  1 2 3 4 5 6

能做到 2n


*/