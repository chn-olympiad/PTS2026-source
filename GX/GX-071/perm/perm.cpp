#include "perm.h"
#include<iostream>
#include<cstdio>
#include<cmath>
#include<algorithm>
#include<string>
#include<cstring>
int a[100010],num=0,l,r;
void init(int c, int t)
{
   
   return ;
}
int er(int k,int n)
{
    int l1=0,r1=l-1,ans;
    while(l1<=r1)
    {
        int mid=l1+r1>>1;
        if(query(mid,r)>k) ans=mid,l1=mid+1;
        else r1=mid-1;
    }
    return ans;
}
int er1(int k,int n)
{
    int l1=r+1,r1=n-1,ans;
    while(l1<=r1)
    {
        int mid=l1+r1>>1;
        if(query(l,mid)>k) ans=mid,r1=mid-1;
        else l1=mid+1;
    }
    return ans;
}
std::vector<int> perm(int n) 
{
    int i;
    memset(a,-1,sizeof(a));
    for(int i=0;i<n;i++)
    {
        if(query(i,i)==1) {l=i,r=i,a[l]=0;break;}
    }
    for(i=0;i<n;i++)
    {
        if(num>=i)
        {
            int p=i,x=l;
            while(i<=num)
            {
                if(a[x]<0) a[x]=p,p++,x++;
            }
            i=p-1;
            continue;
        }
        int pos=query(0,r);
        if(pos>=i)
        {
            
            l=er(num,n);
            num=query(l,r);
            a[l]=i;
        }
        else 
        {
            r=er1(num,n);
            num=query(l,r);
            a[r]=i;
        }
    }
    std::vector<int> p;
    for(int i=0;i<n;i++)
    {
        p[i]=a[i];
    }
    return p;
    
}


