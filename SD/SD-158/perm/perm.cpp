#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int qq[20][20];
int cases,arr[30010],p[30010];
int q[30010],st,ed;
vector<int> ans;
void init(int c, int t) {
    cases=c;
    return;
}
inline int getq(int i,int j)
{
    if(cases>3) return query(i,j);
    return qq[i][j];
}
std::vector<int> perm(int n) {
    int i,j,maxn,l,r,lt,rg,md,x,fl;
    if(n<=10)
    {
        for(i=0;i<=n-1;++i)
        for(j=i;j<=n-1;++j) qq[i][j]=query(i,j);
    }
    if(cases>=9&&cases<=10)
    {
        arr[0]=1;arr[n-1]=n;
        for(i=1;i<=n-2;++i) arr[i]=getq(0,i);
        st=1;ed=p[0]=maxn=0;
        for(i=1;i<=n-1;++i)
        if(arr[i]>maxn+1)
        {
            p[i]=++maxn;
            while(maxn+1<arr[i])
                p[q[st++]]=++maxn;
        }
        else q[++ed]=i;
    }
    else if(cases>=11&&cases<=12)
    {
        lt=0;rg=n-2;
        while(lt<=rg)
        {
            md=(lt+rg)>>1;
            if(getq(0,md)) rg=md-1;
            else lt=md+1;
        }
        p[lt]=0;l=r=lt;
        for(i=1;i<=n-1;++i)
        {
            if(r==n-1) fl=1;
            else if(l==0) fl=0;
            else fl=query(l,r+1)==i;
            if(fl) p[--l]=i;else p[++r]=i;
        }
    }
    else
    {
        lt=0;rg=n-2;
        while(lt<=rg)
        {
            md=(lt+rg)>>1;
            if(getq(0,md)) rg=md-1;
            else lt=md+1;
        }
        st=1;ed=p[lt]=maxn=0;l=r=lt;
        while(maxn!=n-1)
        {
            x=getq(l,n-1);
            if(r==n-1) fl=1;
            else if(l==0) fl=0;
            else fl=x==maxn+1;
            if(!fl)
            {
                lt=r+1;rg=n-2;arr[0]=x;
                while(lt<=rg)
                {
                    md=(lt+rg)>>1;x=getq(l,md);
                    if(x>maxn+1) {arr[0]=x;rg=md-1;}
                    else lt=md+1;
                }
                for(i=r+1;i<=lt-1;++i) q[++ed]=i;
                p[r=lt]=++maxn;
                while(maxn+1<arr[0]) p[q[st++]]=++maxn;
            }
            else
            {
                lt=1;rg=l-1;arr[0]=getq(0,r);
                while(lt<=rg)
                {
                    md=(lt+rg)>>1;x=getq(md,r);
                    if(x>maxn+1) {arr[0]=x;lt=md+1;}
                    else rg=md-1;
                }
                for(i=rg+1;i<=l-1;++i) q[++ed]=i;
                p[l=rg]=++maxn;
                while(maxn+1<arr[0]) p[q[st++]]=++maxn;
            }
        }
    }
    ans.clear();
    for(i=0;i<=n-1;++i) ans.push_back(p[i]);
    return ans;
}
