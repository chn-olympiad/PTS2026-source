#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
int T,tid;
void init(int c,int t){
    tid=c,T=t;
}
namespace slver{

#define db(x...) fprintf(stderr,x)
const int N=505,M=N*N/2;
int n,m,k,p;
bitset<N> e[N],g[N];
int d[N];
struct opt{
    int sk[N];
    vector<pair<int,int> > p;
    void clr(){
        p.clear();
    }
}ans,op;
int mxw;
mt19937 rd(28374);
struct num{
    int w,id;
}c[N];
bool cmp(num &a,num &b){ return a.w>b.w; }
void revert(int u,int v){
    g[u][v]?(g[u][v]=g[v][u]=0):(g[u][v]=g[v][u]=1);
}
void make(){
    for(int i=1;i<=n;++i)
        for(int j=1;j<=n;++j) g[i][j]=e[i][j];
    for(int i=1;i<=n;++i) d[i]=i;
    shuffle(d+1,d+1+n,rd);
    int f=0;
    op.clr();
    for(int i=1;i<=k-2;++i) op.sk[i]=d[i];
    for(int i=n;i>k-2;--i)
        for(int j=i-1;j>k-2;--j){
            int u=d[i],v=d[j];
            if(!g[u][v]){
                // db("%d %d %d\n",d[1],u,v);
                op.p.push_back(make_pair(u,v));
                revert(u,v);
                f^=1;
                for(int c=1;c<=k-2;++c){
                    revert(d[c],u),revert(d[c],v);
                }
            }
        }
    if(f){
        for(int i=1;i<=k-2;++i)
            for(int j=i+1;j<=k-2;++j){
                revert(d[i],d[j]);
            }
    }
    int cnt0=0,cnt1=0;
    for(int i=1;i<=k-2;++i)
        for(int j=i+1;j<=k-2;++j)
            if(!g[d[i]][d[j]]) ++cnt1;
            else ++cnt0;
    int m=0;
    for(int i=n;i>k-2;--i){
        int w=0;
        for(int j=1;j<=k-2;++j)
            if(!g[d[i]][d[j]]) ++w;//,db("%d to %d\n",d[i],d[j]);
        if(w) c[++m]={w,d[i]};
        // db("%d:%d\n",d[i],w);
        // db("--\n");
    }


    // int sss=0;
    // for(int i=1;i<=n;++i)
    //     for(int j=i+1;j<=n;++j)
    //         sss+=g[i][j];
    // db("%d??%d\n",m,sss);
    
    
    sort(c+1,c+1+m,cmp),(m&1)?--m:0;


    // db("cnt0 %d,cnt1 %d\n",cnt0,cnt1);
    // for(int i=1;i<=m;++i) db("%d:%d   ",c[i].id,c[i].w);
    // db("\n");



    int val[2]={0,0},ss=0;
    for(int i=1,fh=1;i<=m;i+=2,fh^=1){
        // db("??%d %d %d:%d\n",d[1],c[i].id,c[i+1].id,c[i].w+c[i+1].w-1);
        ss+=c[i].w+c[i+1].w-1;
        if(c[i].w+c[i+1].w-1<=0){
            m=i-1;
            break;
        }
        // db("%d:%d\n",fh,ss);
        val[fh]=ss;
    }
    val[0]+=cnt0,val[1]+=cnt1;
    // db("val0 %d,val1 %d\n",val[0],val[1]);
    if(val[0]>val[1]){
        if((m>>1)&1) m-=2;
        for(int i=1;i<=m;i+=2){
            int u=c[i].id,v=c[i+1].id;
            revert(u,v);
            // db("%d %d %d\n",d[1],u,v);
            op.p.push_back(make_pair(u,v));
        }
        for(int i=1;i<=m;++i){
            int u=c[i].id;
            for(int j=1;j<=k-2;++j)
                revert(d[j],u);
        }
    }else{
        // db("m %d\n",m);
        if(!((m>>1)&1)) m-=2;
        for(int i=1;i<=m;i+=2){
            int u=c[i].id,v=c[i+1].id;
            revert(u,v);
            // db("%d %d %d\n",d[1],u,v);
            op.p.push_back(make_pair(u,v));
        }
        for(int i=1;i<=m;++i){
            int u=c[i].id;
            for(int j=1;j<=k-2;++j)
                revert(d[j],u);
        }
        for(int i=1;i<=k-2;++i)
            for(int j=i+1;j<=k-2;++j){
                revert(d[i],d[j]);
            }
    }
    int sum=0;
    for(int i=1;i<=n;++i)
        for(int j=i+1;j<=n;++j) sum+=g[i][j];
    if(sum>mxw){
        mxw=sum;
        ans=op;
    }
}
void slv(){
    if(k==2){
        report(n*(n-1)/2);
        for(int i=1;i<=n;++i)
            for(int j=i+1;j<=n;++j)
                if(!e[i][j]){
                    vector<int> s;
                    s.push_back(i),s.push_back(j);
                    invert(s);
                }
        for(int i=1;i<=n;++i)
            for(int j=1;j<=n;++j) e[i][j]=0;
        return ;
    }
    ans.clr(),mxw=0;
    if(k==3){
        make();
    }else{
        for(int T=1;T<=10;++T){
            make();
        }
    }
    report(mxw);
    vector<int> sk;
    for(int i=1;i<=k-2;++i) sk.push_back(ans.sk[i]);
    for(auto &c:ans.p){
        vector<int> s=sk;
        s.push_back(c.first),s.push_back(c.second);
        invert(s);
    }
    for(int i=1;i<=n;++i)
        for(int j=1;j<=n;++j) e[i][j]=0;
}


}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
    slver::n=n;
    slver::m=m;
    slver::k=k;
    slver::p=p;
    for(int i=0;i<m;++i) slver::e[u[i]][v[i]]=slver::e[v[i]][u[i]]=1;
    slver::slv();
}