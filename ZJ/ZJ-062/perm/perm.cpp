#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
const int maxn=3e4+5;
int C,mex[maxn];
void init(int c,int t){
    //freopen("perm.in","r",stdin);
    //freopen("perm.out","w",stdout);
    C=c;
    return;
}
vector<int>a,pos;set<int>mp;
int N;
inline void dfs(int lx,int rx,int now,int last){
    if(now==N) return;
    if(last>now){
        int p=*(mp.lower_bound(lx));
        mp.erase(p);pos[now]=p;
        dfs(lx,rx,now+1,last);
        return;
    }
    int k1=query(0,rx);
    if(k1>now){
        int p=-1,kk;
        for(int l=0,r=lx-1;l<=r;){
            int mid=(l+r)>>1;
            int k=query(mid,rx);
            if(k>now){
                p=mid;
                kk=k;
                l=mid+1;
            }
            else r=mid-1;
        }
        mp.erase(p);pos[now]=p;
        dfs(p,rx,now+1,kk);
    }
    else{
        int p=-1,kk;
        for(int l=rx+1,r=N-1;l<=r;){
            int mid=(l+r)>>1;
            int k=query(lx,mid);
            if(k>now){
                p=mid;
                kk=k;
                r=mid-1;
            }
            else l=mid+1;
        }
        mp.erase(p);pos[now]=p;
        dfs(lx,p,now+1,kk);
    }
}
vector<int>perm(int n){
    N=n;a.clear();pos.clear();
    for(int i=1;i<=n;++i) a.push_back(-1);
    for(int i=1;i<=n;++i) pos.push_back(-1);
    mp.clear();
    for(int i=0;i<n;++i) mp.insert(i);
    if(C==9||C==10){
        int p0=0;
        mex[0]=1;pos[0]=0;
        for(int i=1;i<n;++i){
            mex[i]=query(0,i);
        }
        int lx=0,rx=0;int last=1;
        mp.erase(0);
        for(int now=1;now<n;++now){
            if(last>now){
                int p=*(mp.lower_bound(lx));
                mp.erase(p);pos[now]=p;
                continue;
            }
            int x=upper_bound(mex+1+rx,mex+n,now)-mex;
            pos[now]=x;last=mex[x];rx=x;mp.erase(x);
        }
        for(int i=0;i<n;++i){
            a[pos[i]]=i;
        }
        return a;
    }
    int p0=-1,k0;
    for(int l=0,r=n-1;l<=r;){
        int mid=(l+r)>>1;
        int k=query(0,mid);
        if(k!=0){
            p0=mid;
            k0=k;
            r=mid-1;
        }
        else l=mid+1;
    }
    if(C==11||C==12){
        pos[0]=p0;
        int lx=p0,rx=p0;
        for(int now=1;now<n;++now){
            if(lx==0){
                ++rx;pos[now]=rx;
            }
            else if(rx==n-1){
                --lx;pos[now]=lx;
            }
            else{
                int k=query(lx-1,rx);
                if(k<=now) ++rx,pos[now]=rx;
                else --lx,pos[now]=lx;
            }
        }
        for(int i=0;i<n;++i){
            a[pos[i]]=i;
        }
        return a;
    }
    int p1=-1,k1;
    if(k0==1){
        for(int l=p0+1,r=n-1;l<=r;){
            int mid=(l+r)>>1;
            int k=query(p0,mid);
            if(k!=1){
                p1=mid;
                k1=k;
                r=mid-1;
            }
            else l=mid+1;
        }
    }
    else{
        for(int l=0,r=p0-1;l<=r;){
            int mid=(l+r)>>1;
            int k=query(mid,p0);
            if(k!=1){
                p1=mid;
                k1=k;
                l=mid+1;
            }
            else r=mid-1;
        }
    }
    pos[0]=p0,pos[1]=p1;
    mp.erase(p0);mp.erase(p1);
    dfs(min(p0,p1),max(p0,p1),2,k1);
    for(int i=0;i<n;++i){
        a[pos[i]]=i;
    }
    //for(int i=0;i<n;++i){
    //    cerr<<a[i]<<' ';
    //}
    //cerr<<'\n';
    return a;
}
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
//ihbcql
//TeamA$2026SX_Day2*AC~
/*
交互题要不要写freopen啊
为什么省选会有交互题啊
要是文件输入输出搞错了导致T1爆零那我真的是世界上最唐的选手了
*/
