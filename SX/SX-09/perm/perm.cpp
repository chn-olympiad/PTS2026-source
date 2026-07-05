#include<bits/stdc++.h>
#include "perm.h"
#define N 30004
using namespace std;
int c,t;
void init(int x,int y){
    c=x,t=y;
    return;
}
int b[N];
bool s[N];
int n;
namespace _1_{
    int f[20][20],a[20];
    bool v[20];
    bool fd;
    void dfs(int x){
        if(fd) return;
        if(x==n-1){
            bool flag=1;
            for(int l=0;l<n;++l){
                for(int i=0;i<n;++i) s[i]=0;
                int mex=0;
                for(int r=l;r<n;++r){
                    s[a[r]]=1;
                    while(s[mex]) ++mex;
                    if(f[l][r]!=mex) flag=0;
                }
            }
            if(flag){
                fd=1;
                for(int i=0;i<n;++i) b[i]=a[i];
            }
            return;
        }
        for(int i=0;i<n;++i){
            if(v[i]) continue;
            v[i]=1;
            a[x]=i;
            dfs(x+1);
            v[i]=0;
        }
    }
}
namespace _2_{
    struct Node{
        int k,opt;
        bool operator<(const Node &o){
            return b[k]>b[o.k];
        }
    }d[N];
    int m;
}
vector<int> perm(int x){
    n=x;
    vector<int> q(n);
    if(c<=3){
        using namespace _1_;
        for(int l=0;l<n;++l){
            for(int r=l;r<n;++r) f[l][r]=query(l,r);
        }
        a[0]=f[1][n-1];
        a[n-1]=f[0][n-2];
        v[a[0]]=v[a[n-1]]=1;
        fd=0;
        dfs(1);
        v[a[0]]=v[a[n-1]]=0;
    }
    else if(c==9||c==10){
        for(int i=0;i<n;++i) s[i]=0;
        int v=n-1,nw=n;
        for(int r=n-2;~r;--r){
            int mex=query(0,r);
            s[mex]=1;
            if(mex!=nw){
                s[mex]=1;
                b[r+1]=mex;
                nw=mex;
            }else{
                while(s[v]) v--;
                s[v]=1;
                b[r+1]=v;
            }
        }
        b[0]=0;
    }
    else if(c==11||c==12){
        for(int i=0;i<n;++i) b[i]=0;
        int p=n-1;
        for(int i=1;i<n;++i){
            b[i-1]=query(i,n-1);
            if(!b[i-1]){
                p=i-1;
                break;
            }
        }
        for(int i=n-2;i>=p;--i){
            b[i+1]=query(0,i);
            if(!b[i+1]) break;
        }
    }
    else{
        using namespace _2_;
        for(int i=0;i<n;++i) b[i]=0,s[i]=0;
        int nw=n,p=n-1;
        m=0;
        for(int i=1;i<n;++i){
            int mex=query(i,n-1);
            if(mex!=nw){
                s[mex]=1;
                b[i-1]=mex;
                d[++m]=(Node){i-1,0};
                nw=mex;
            }
            if(!nw){
                p=i-1;
                break;
            }
        }
        nw=n;
        for(int i=n-2;i>=p;--i){
            int mex=query(0,i);
            if(mex!=nw){
                s[mex]=1;
                b[i+1]=mex;
                d[++m]=(Node){i+1,1};
                nw=mex;
            }
        }
        sort(d+1,d+m+1);
        int v=n-1;
        for(int i=1;i<=m;++i){
            if(!d[i].opt){//left
                for(int j=d[i].k+1;b[j]==0&&j<p;++j){
                    while(s[v]) v--;
                    s[v]=1;
                    b[j]=v;
                }
            }else{
                for(int j=d[i].k-1;b[j]==0&&j>p;--j){
                    while(s[v]) v--;
                    s[v]=1;
                    b[j]=v;
                }
            }
        }
    }
    for(int i=0;i<n;++i) q[i]=b[i];
    return q;
}