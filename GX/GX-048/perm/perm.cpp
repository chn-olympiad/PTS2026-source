#include<iostream>
#include<cstdio>
#include<algorithm>
#include<vector>
#include<cstring>
#include "perm.h"
#define ll long long
using namespace std;
const int N=30005,M=20000;
int c,T,n,a[M][M],v[N];
void init(int x,int y){c=x,T=y;}
int ask(int l,int r)
{
    if(l<M&&r<M)
    {
        if(a[l][r]!=-1) return a[l][r];
        return a[l][r]=query(l,r);
    }
    return query(l,r);
}
vector<int> perm(int x)
{
    n=x;
    for(int i=0;i<n;i++) v[i]=0;
    memset(a,-1,sizeof a);
    vector<int>ans(n);
    int l=0,r=n-1,pos0=-1;
    while(l<=r)
    {
        int mid=l+(r-l)/2;
        if(ask(0,mid)!=0) pos0=mid,r=mid-1;
        else l=mid+1;
    }
    v[ans[pos0]=0]=1;

    int pos1=-1,res=-1;
    if(ask(0,pos0)!=1)
    {
        l=0,r=pos0-1;
        while(l<=r)
        {
            int mid=l+(r-l)/2,now=ask(mid,pos0);
            if(now!=1) pos1=mid,res=now,l=mid+1;
            else r=mid-1;
        }
    }
    else
    {
        l=pos0+1,r=n-1;
        while(l<=r)
        {
            int mid=l+(r-l)/2,now=ask(pos0,mid);
            if(now!=1) pos1=mid,res=now,r=mid-1;
            else l=mid+1;
        }
    }
    v[ans[pos1]=1]=1;
    if(n==2) return ans;

//    cout<<"pos0="<<pos0<<" pos1="<<pos1<<"\n";

    int L=min(pos0,pos1),R=max(pos0,pos1);
    for(int i=L+1,tmp=2;tmp<res&&i<R;i++) v[ans[i]=tmp++]=1;
    for(int w=res;w<n&&(L!=0||R!=n-1);w++)
    {

//        cout<<"w="<<w<<" L="<<L<<" R="<<R<<"\n";
//        for(int cur:ans) cout<<cur<<" ";cout<<"\n";

        int pos=-1;
        if(ask(0,R)!=w)
        {
            l=0,r=L-1;
            while(l<=r)
            {
                int mid=l+(r-l)/2,now=ask(mid,R);
                if(now!=w) pos=mid,res=now,l=mid+1;
                else r=mid-1;
            }
        }
        else
        {
            l=R+1,r=n-1;
            while(l<=r)
            {
                int mid=l+(r-l)/2,now=ask(L,mid);
                if(now!=w) pos=mid,res=now,r=mid-1;
                else l=mid+1;
            }
        }
        v[ans[pos]=w]=1;
        L=min(L,pos),R=max(R,pos);
        for(int i=L+1,tmp=2;tmp<res&&i<R;i++)
        {
            while(i<R&&(i==pos0||ans[i]!=0)) i++;
            while(tmp<res&&v[tmp]) tmp++;
            if(i<R&&tmp<res) v[ans[i]=tmp]=1;
        }
        w=res-1;
    }
    for(int i=0,tmp=2;tmp<n&&i<n;i++)
    {
        while(i<<n&&(i==pos0||ans[i]!=0)) i++;
        while(tmp<n&&v[tmp]) tmp++;
        if(i<n&&tmp<n) v[ans[i]=tmp]=1;
    }

//    for(int cur:ans) cout<<cur<<" ";cout<<"\n";

    return ans;
}

//int main()
//{
//    perm(3);
//    return 0;
//}
