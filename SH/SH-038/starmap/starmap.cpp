#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t) {
    return;
}
bool f[509][509];
int r;
typedef pair<int,int> pii;
typedef set<int> st;
set<pii> s;
st Q;
map<st,int> e;
int K,ot[509];
st W;
st o,z[509];
vector<int> V,B;
inline void upd(int u,int v){
    if(u>v) swap(u,v);
    if(f[u][v]){
        f[u][v]=0,f[v][u]=0;
        if(u>3) s.insert((pii){u,v}),z[u].insert(v),z[v].insert(u);
        --r;
    }
    else{
        f[u][v]=1,f[v][u]=1;
        if(u>3) s.erase((pii){u,v}),z[u].erase(v),z[v].erase(u);
        ++r;
    }
}
inline void upd2(vector<int> P){
    o.clear();
    for(int i=0;i<P.size();++i) o.insert(P[i]);
    ++e[o];
    for(int i=0;i+1<P.size();++i) for(int j=i+1;j<P.size();++j) upd(P[i],P[j]);
}
inline void g(int u,int w,int v,int t,bool up=1){
    o.clear();
    for(int i=1,j=0;j<K-2;++i) if(i!=u&&i!=w&&i!=v&&i!=t) o.insert(i),++j;
    o.insert(u),o.insert(w);
    ++e[o];//{u,w}
    o.erase(u),o.insert(v);
    ++e[o];//{w,v}
    o.erase(w),o.insert(t);
    ++e[o];//{v,t}
    o.erase(v),o.insert(u);
    ++e[o];//{t,u}
    if(up) upd(u,w),upd(w,v),upd(v,t),upd(t,u);
}
inline void upd3(int u,int v,int w){
    st O;
    O.clear();
    for(int i=1,j=0;j<K-2;++i) if(i!=u&&i!=v&&i!=w) O.insert(i),++j;
    O.insert(u),O.insert(v);
    ++e[O],upd(u,v);//{u,v}
    O.erase(u),O.insert(w);
    ++e[O],upd(v,w);//{v,w}
    O.erase(v),O.erase(w);
    while(!O.empty()){
        int x=*O.begin();
        O.erase(x);
        int y=*O.begin();
        O.erase(y);
        g(u,x,w,y,0);
    }
}
inline void upd4(int u,int v,int u2,int v2){
    o.clear();
    for(int i=1,j=0;j<K-2;++i) if(i!=u&&i!=v&&i!=u2&&i!=v2&&i!=3) o.insert(i),++j;
    o.insert(3),o.insert(u);
    ++e[o],upd(3,u);//{3,u}
    o.erase(3),o.insert(v);
    ++e[o],upd(u,v);//{u,v}
    o.erase(u),o.insert(3);
    ++e[o],upd(3,v);//{3,v}
    o.erase(v),o.insert(u2);
    ++e[o],upd(3,u2);//{3,u2}
    o.erase(3),o.insert(v2);
    ++e[o],upd(u2,v2);//{u2,v2}
    o.erase(u2),o.insert(3);
    ++e[o],upd(v2,3);//{3,v2}
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v) {
    if(k==2){
        memset(f,0,sizeof(f));
        for(int i=0;i<m;++i) f[u[i]][v[i]]=f[v[i]][u[i]]=1;
        report(n*(n-1)/2);
        for(int i=1;i<n;++i) for(int j=i+1;j<=n;++j) if(!f[i][j]) V.clear(),V.push_back(i),V.push_back(j),invert(V);
        return;
    }
    memset(f,0,sizeof(f)),K=k,memset(ot,0,sizeof(ot));
    for(int i=0;i<m;++i) if(u[i]>v[i]) swap(u[i],v[i]);
    for(int i=1;i<=n;++i) ot[i]=n-1;
    for(int i=0;i<m;++i) f[u[i]][v[i]]=f[v[i]][u[i]]=1,--ot[u[i]],--ot[v[i]];
    s.clear(),e.clear(),r=m;
    for(int i=1;i<=n;++i) z[i].clear();
    for(int i=4;i<n;++i) for(int j=i+1;j<=n;++j) if(!f[i][j]) s.insert((pii){i,j}),z[i].insert(j),z[j].insert(i);
    if(k%2==0){
        Q.clear();
        for(int i=1;i<=n;++i) if(ot[i]&1) Q.insert(i);
        while(Q.size()>=k){
            V.clear();
            for(int i=0;i<k;++i) V.push_back(*Q.begin()),Q.erase(Q.begin());
            upd2(V);
        }
        while(Q.size()>=2){
            V.clear(),B.clear();
            int u=*Q.begin();
            Q.erase(u);
            int v=*Q.begin();
            Q.erase(v);
            for(int i=1,j=0;i<=n,j<k-1;++i) if(i!=u&&i!=v) V.push_back(i),B.push_back(i),++j;
            V.push_back(u),B.push_back(v);
            upd2(V),upd2(B);
        }
    }
    for(int i=4;i<=n;++i){
        while(z[i].size()>1){
            set<int>::iterator p=z[i].begin();
            int u=*p;
            ++p;
            int v=*p;
            g(u,i,v,1);
        }
        if(z[i].size()==1){
            int u=*z[i].begin();
            int v=1,k=2;
            if(z[u].size()>=2){
                set<int>::iterator p=z[u].begin();
                if(*p==i) ++p;
                v=*p,k=1;
            }
            g(i,u,v,k);
        }
    }
    for(int i=4;i<=n;++i){
        if(!f[1][i]&&!f[2][i]) g(1,i,2,3);
        else if(!f[1][i]) g(2,1,i,3);
        else if(!f[2][i]) g(1,2,i,3);
    }
    if(k==3&&((f[1][2]&&f[2][3])||(f[2][3]&&f[1][3])||(f[1][2]&&f[1][3]))) o.clear(),o.insert(1),o.insert(2),o.insert(3),++e[o],upd(1,2),upd(2,3),upd(1,3);
    W.clear();
    for(int i=1;i<=n;++i) if(i!=3&&!f[i][3]) W.insert(i);
    if(k==3){
        if(!f[1][2]){
            W.erase(1),W.erase(2);
            o.clear(),o.insert(1),o.insert(2),o.insert(3),++e[o],upd(1,2),upd(1,3),upd(2,3);
        }
        while(W.size()>=2){
            int u=*W.begin();
            W.erase(u);
            int v=*W.begin();
            W.erase(v);
            o.clear(),o.insert(u),o.insert(v),o.insert(3),++e[o],upd(u,v),upd(v,3),upd(3,u);
        }
    }
    else if(k%2==0){
        if(!f[1][2]) upd3(1,2,3);
        while(W.size()>=2){
            int u=*W.begin();
            W.erase(u);
            int v=*W.begin();
            W.erase(v);
            upd3(u,3,v);
        }
    }
    else{
        if(!f[1][2]&&!f[1][3]&&W.size()>=2&&(W.size()>=3||f[2][3])){
            set<int>::iterator p=W.begin();
            while(*p==1||*p==2) ++p;
            int u=*p;
            g(2,1,3,u),W.erase(1),W.erase(u);
        }
        if(!f[2][3]&&!f[1][2]&&W.size()>=2&&(W.size()>=3||f[1][3])){
            set<int>::iterator p=W.begin();
            while(*p==1||*p==2) ++p;
            int u=*p;
            g(1,2,3,u),W.erase(2),W.erase(u);
        }
        if(k!=n-2) while(W.size()>=4){
            int u=*W.begin();
            W.erase(u);
            int v=*W.begin();
            W.erase(v);
            int u2=*W.begin();
            W.erase(u2);
            int v2=*W.begin();
            W.erase(v2);
            upd4(u,v,u2,v2);
        }
    }
    report(r);
    for(map<st,int>::iterator i=e.begin();i!=e.end();++i) if(i->second&1){
        V.clear();
        for(st::iterator j=i->first.begin();j!=i->first.end();++j) V.push_back(*j);
        invert(V);
    }
}