#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int mx=1<<14;
int arr[110][110],brr[110],bs[110];
vector<int> val[110];
int pp[mx+10],ss[mx+10];
bitset<72> a[110],pre[mx+10],suf[mx+10],b,ans;
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    int i,j,K,x,nn=0,mm=0,nnn=0,pree,ams,num,l,r;
    for(i=0;i<=n-1;++i)
        for(j=i+1;j<=n-1;++j)
            arr[i][j]=arr[j][i]=nn++;
    for(j=0;j<=nn-1;++j) {bs[j]=0;a[j].reset();}
    for(i=0;i<=(1<<n)-1;++i)
    {
        mm=0;
        for(j=0;j<=n-1;++j)
        if(i&(1<<j)) brr[mm++]=j;
        if(mm!=k) continue;
        val[nnn].clear();
        for(j=0;j<=mm-1;++j) val[nnn].push_back(brr[j]+1);
        x=0;b.reset();b[nnn]=true;
        for(j=0;j<=mm-1;++j)
        for(K=j+1;K<=mm-1;++K)
            x^=1<<arr[brr[j]][brr[K]];
        for(j=nn-1;j>=0;--j)
        if(x&(1<<j))
        {
            if(bs[j]) {x^=bs[j];b^=a[j];}
            else
            {
                bs[j]=x;a[j]=b;
                break;
            }
        }
        nnn++;
    }
    pree=0;
    for(i=0;i<=m-1;++i)
        pree^=(1<<arr[u[i]-1][v[i]-1]);
    ams=-1;pre[0].reset();suf[0].reset();
    l=nn>>1;r=nn-l;pp[0]=ss[0]=0;
    for(i=1;i<=(1<<l)-1;++i)
    {
        x=log2(i&(-i));
        pre[i]=pre[i-(1<<x)]^a[x];
        pp[i]=pp[i-(1<<x)]^bs[x];
    }
    for(i=1;i<=(1<<r)-1;++i)
    {
        x=log2(i&(-i));
        suf[i]=suf[i-(1<<x)]^a[x+l];
        ss[i]=ss[i-(1<<x)]^bs[x+l];
    }
    for(i=0;i<=(1<<nn)-1;++i)
    {
        x=pree^pp[i&(1<<l)-1]^ss[i>>l];
        b=pre[i&(1<<l)-1]^suf[i>>l];
        bitset<30> bbb=x;
        num=bbb.count();
        if(num>ams)
        {
            ams=num;
            ans=b;
        }
    }
    report(ams);
    for(i=0;i<=nn-1;++i)
    if(ans[i]) invert(val[i]);
    return;
}
