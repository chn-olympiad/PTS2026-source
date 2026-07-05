#include <bits/stdc++.h>
#include "perm.h"
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
using namespace std;
const int maxn=1e5+10;
const int inf=1e9;
void init(int c,int t){return;}
int n,Mem[maxn],w[maxn],pp,nxtl[maxn],nxtr[maxn],ans[maxn],nxt[maxn],occ[maxn];
inline int qr(int l,int r)
{
    //printf("? %d %d\n",l,r);
    //int res;scanf("%d",&res);return res;
    return query(l-1,r-1);
}
vector<int> perm(int N)
{
    n=N;
    fill(w,w+n+1,-1);fill(Mem,Mem+n+1,-1);fill(occ,occ+n+1,0);fill(ans+1,ans+n+1,-1);pp=-1;
    for(int i=2;i<=n;i++)
    {
        Mem[i]=qr(i,n);
        if(Mem[i]==0){pp=i-1;break;}
    }
    if(pp==-1)pp=n;
    int mex=Mem[pp];w[pp]=0;
    for(int i=pp-1;i>=1;i--)
    {
        if(Mem[i]==mex)continue;
        w[i]=mex;mex=Mem[i];
    }
    mex=qr(1,pp);
    for(int i=pp+1;i<=n;i++)
    {
        int nw=((i==n)?n:qr(1,i));
        if(nw==mex)continue;
        w[i]=mex;mex=nw;
    }
    assert(w[1]!=-1 && w[n]!=-1);
    for(int i=1;i<=n;i++)if(w[i]!=-1)occ[w[i]]=1;
    occ[n]=1;nxt[n]=n;
    for(int i=n-1;i>=0;i--)nxt[i]=((occ[i])?i:nxt[i+1]);
    for(int i=1;i<=pp;i++)nxtl[i]=((w[i]!=-1)?i:nxtl[i-1]);
    for(int i=n;i>=pp;i--)nxtr[i]=((w[i]!=-1)?i:nxtr[i+1]);
    int L=pp,R=pp,lst=0;ans[pp]=0;vector<int> vec;//ok pos
    for(int i=1;i<=n;i++)if(w[i]!=-1)ans[i]=w[i];
    while(L!=1 || R!=n)
    {
        int wl=((L==1)?inf:w[nxtl[L-1]]),wr=((R==n)?inf:w[nxtr[R+1]]);
        if(wl<wr)
        {
            int pos=nxtl[L-1];
            for(int i=pos;i<=L;i++)if(w[i]==-1)vec.push_back(i);
            for(int i=wl+1;i<=nxt[wl+1]-1;i++)
            {
                assert(vec.size());
                ans[vec.back()]=i;vec.pop_back();
            }
            L=pos;lst=wl;
        }
        else
        {
            int pos=nxtr[R+1];
            for(int i=R;i<=pos;i++)if(w[i]==-1)vec.push_back(i);
            //printf("wr %d,nxt %d\n",wr,nxt[wr+1]);
            for(int i=wr+1;i<=nxt[wr+1]-1;i++)
            {
                assert(vec.size());//printf("fill in %d\n",i);
                ans[vec.back()]=i;vec.pop_back();
            }
            R=pos;lst=wr;
        }
    }/*
    if(vec.size())
    {
        assert(vec.size()==1);
        ans[vec.back()]=n-1;vec.pop_back();
    }*/
    for(int i=1;i<=n;i++)assert(ans[i]!=-1);
    vector<int> res;for(int i=1;i<=n;i++)res.push_back(ans[i]);
    return res;
}/*
signed main()
{
    int cid,tc,n;cin>>cid>>tc;
    while(tc--)
    {
        cin>>n;vector<int> ans=perm(n);
        for(auto nw:ans)printf("%d ",nw);
        puts("");
    }
}*/
