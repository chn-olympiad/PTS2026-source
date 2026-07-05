#include<bits/stdc++.h>
#include "perm.h"
namespace myslv{
    using namespace std;
    int cid,T,n;
    void init(int c,int t){
        cid=c,T=t;
    }
    int qmn(int l,int r){
        if(l==1)return r==n?1:query(r,n-1)+1;
        if(r==n)return query(0,l-2)+1;
        // assert(0),cerr;
        return 0;
    }
    struct seg{int l,r,i;};
    vector<int>fa;
    int gf(int u){return fa[u]==u?u:fa[u]=gf(fa[u]);}
    vector<int>guess(int _n){
        n=_n;
        vector<int>pr(n+5,0),sf(n+5,0);
        int p=1;
        while(p<=n&&(pr[p]=qmn(1,p))>1)sf[p++]=1;
        sf[p]=1;
        for(int i=p+1;i<=n;i++)pr[i]=1,sf[i]=qmn(i,n);
        pr[0]=sf[n+1]=n+1;
        vector<seg>sg(n+5,{1,n,0});
        // cerr<<"pr: ";
        // for(int i=0;i<=n+1;i++)cerr<<pr[i]<<" ";
        // cerr<<"\n";
        // cerr<<"sf: ";
        // for(int i=0;i<=n+1;i++)cerr<<sf[i]<<" ";
        // cerr<<"\n";
        // cerr<<"fghfgh\n";
        for(int i=n,j=1;i;i--)if(pr[i]!=pr[i-1]){
            // cerr<<"ls: "<<i<<' '<<j<<"\n";
            sg[j].l=sg[j].r=i,j++;
            for(;j<pr[i-1];j++){
                sg[j].l=max(sg[j].l,i+1);
                // cerr<<"l: "<<i<<' '<<j<<"\n";
            }
        }
        // cerr<<"fghfgh\n";
        for(int i=1,j=1;i<=n;i++)if(sf[i]!=sf[i+1]){
            sg[j].l=sg[j].r=i,j++;
            for(;j<sf[i+1];j++){
                sg[j].r=min(sg[j].r,i-1);
            }
        }
        // cerr<<"fghfgh\n";
        for(int i=1;i<=n;i++)sg[i].i=i;
        sort(sg.begin()+1,sg.begin()+n+1,[](seg a,seg b){
            return a.r==b.r?a.l>b.l:a.r<b.r;
        });
        // cerr<<"fghfgh\n";
        fa=vector<int>(n+5,0);
        // for(int i=1;i<=n;i++)
        //     cerr<<sg[i].l<<' '<<sg[i].r<<' '<<sg[i].i<<"\n";
        for(int i=1;i<=n;i++)fa[i]=i;
        vector<int>ans(n,-1);
        for(int i=1;i<=n;i++){
            auto[l,r,v]=sg[i];
            // cerr<<i<<' '<<l<<' '<<r<<"\n";
            l=gf(l);
            // cerr<<l<<"\n";
            ans[l-1]=v-1;
            fa[l]=l+1;
        }
        // cerr<<"ans: ";
        // for(int i=0;i<n;i++)
        //     cerr<<ans[i]<<' ';
        // cerr<<"\n";
        // cerr<<"fghfgh\n";
        return ans;
    }
}
void init(int c, int t) {
    myslv::init(c,t);
    return;
}
std::vector<int> perm(int n) {
    return myslv::guess(n);
}

/*
O(n^3) grader?
what are you doing???
*/