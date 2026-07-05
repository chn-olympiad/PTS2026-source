#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

int C,T,L,R,nn;

void init(int c, int t) {
    C=c,T=t;
}
map<pair<int,int>,int>f;
int Query(int l,int r) {
    //if(l!=0)cerr<<l<<' '<<r<<'\n';
    if(l==0&&r==nn-1)return nn;
    if(f.find({l,r})!=f.end())return f[{l,r}];
    else return f[{l,r}]=query(l,r);
}
vector<int>ans;
queue<int>q;
std::vector<int> perm(int n) {
    //cerr<<1<<'\n';
    nn=n;
    ans.clear();ans.resize(n);
    f.clear();
    while(q.size())q.pop();
    int l=0,r=n-1,res=0;
    if(C==9||C==10)res=0;
    else {
        while(l<=r) {
            int mid=(l+r)>>1;
            if(Query(l,mid)>0)r=mid-1,res=mid;
            else l=mid+1;
        }
    }
    //cerr<<res<<'\n';
    L=R=res;
    int now=1;
    //int las,dir;
    //if(query(0,R)>1)las=
    for(int i=1;i<=n-1;i++) {
        int tmpl=L,tmpr=R;
        if(i<now) {
            ans[q.front()]=i;
            q.pop();
            continue;
        }
        if(L==0) {
            while(now<=i) {
                R++;
                //cerr<<L<<' '<<R<<'\n';
                now=Query(L,R);
            }
            ans[R]=i;
            for(int j=tmpr+1;j<R;j++)q.push(j);
        } else if(R==n-1) {
            while(now<=i) {
                L--;
                //cerr<<L<<' '<<R<<'\n';
                now=Query(L,R);
            }
            ans[L]=i;
            for(int j=L+1;j<tmpl;j++)q.push(j);
        } else if(Query(0,R)>i) {
            while(now<=i) {
                L--;
                //cerr<<L<<' '<<R<<'\n';
                now=Query(L,R);
            }
            ans[L]=i;
            for(int j=L+1;j<tmpl;j++)q.push(j);
        } else {
            while(now<=i) {
                R++;
                //cerr<<L<<' '<<R<<'\n';
                now=Query(L,R);
            }
            ans[R]=i;
            for(int j=tmpr+1;j<R;j++)q.push(j);
        }
    }
    //cerr<<'2'<<'\n';
    return ans;
}
