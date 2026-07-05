#include<iostream>
#include<vector>
using namespace std;
#include "perm.h"

void init(int c, int t) {
    return;
}

vector<int> y;


int w,N;

int C0(int a,int b)
{
    if(a==b)
    {
        y[a]=0;
        return a;
    }
    int m=(a+b)>>1;
    if(query(a,m))return C0(a,m);
    return C0(m+1,b);
}


int a,b;

int C()
{
    int h,a1,b1,m,g;
    if(a>0&&query(0,b)>w)
    {
        a1=0;
        b1=a-1;
        while(a1<=b1)
        {
            m=(a1+b1)>>1;
            h=query(m,b);
            if(h>w)
            {
                g=m;
                a1=m+1;
            }
            else b1=m-1;
        }
        y[a=g]=w;
        return query(a,b);
    }
    else
    {
        a1=b+1;
        b1=N-1;
        while(a1<=b1)
        {
            m=(a1+b1)>>1;
            h=query(a,m);
            if(h>w)
            {
                g=m;
                b1=m-1;
            }
            else a1=m+1;
        }
        y[b=g]=w;
        return query(a,b);
    }
}

vector<int> perm(int n)
{
    N=n;
    int i,h;
    y.clear();
    y.resize(n);
    for(i=0;i<n;i++)y[i]=-1;
    a=C0(0,n-1);
    b=a;
    w=1;
    while(w<n)
    {
        h=C();
        w++;
        for(i=a;i<=b&&w<h;i++)if(y[i]==-1)y[i]=w++;
    }
    return y;
}
