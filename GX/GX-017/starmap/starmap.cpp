#include "starmap.h"
#include<iostream>
#include<cstring>
using namespace std;
int n1,k1;
int H(int a,int b)
{
    if(a>b)swap(a,b);
    return a*n1+b;
}

void init(int c, int t) {
    return;
}

struct I{int C,K;}y[8*8+1][1<<16];

int F,q[21];

void K()
{
    int i,j,w=0;
    for(i=1;i<=k1;i++)
        for(j=i+1;j<=k1;j++)
            w|=(1<<H(q[i],q[j]));
    for(i=0;i<(1<<(n1*n1));i++)if(y[F-1][i].C)y[F][i^w]={1,i};
}

void dfs(int l,int k)
{
    if(k==0)
    {
        K();
        return;
    }
    int i;
    for(i=l+1;i<n1-k+1;i++)
    {
        q[k]=i;
        dfs(i,k-1);
    }
}

int o;

vector<int> p;
bool r[21];

void S(int l,int x)
{
    if(l!=0)
    {
        S(l-1,y[l][x].K);
        p.clear();
        int i,j,X=(x^y[l][x].K);
        for(i=0;i<n1;i++)r[i]=0;
        for(i=0;i<n1;i++)if(!r[i])
        {
            for(j=i+1;j<n1;j++)if(X&(1<<H(i,j)))
            {
                if(!r[j])
                {
                    p.push_back(j+1);
                    r[j]=1;
                }
                p.push_back(i+1);
                r[i]=1;
                break;
            }
        }
        invert(p);
    }
}

void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v)
{
    int i,j,h,w=0;
    F=0;
    n1=n;
    k1=k;
    memset(y,0,sizeof y);
    for(i=0;i<m;i++)
    {
        j=--u[i];
        h=--v[i];
        w|=(1<<H(j,h));
    }
    y[0][w]={1,-1};
    for(i=1;i<=n*n;i++)
    {
        F=i;
        dfs(-1,k);
    }
    h=0;
    w=0;
    o=n*n;
    for(i=0;i<(1<<(n*n));i++)if(y[n*n][i].C)
    {
        if(y[n*n][i].C>w)
        {
            w=y[n*n][i].C;
            h=i;
        }
    }
    for(i=0;i<(1<<(n*n));i++)if(y[n*n-1][i].C)
    {
        if(y[n*n-1][i].C>w)
        {
            w=y[n*n-1][i].C;
            h=i;
            o=n*n-1;
        }
    }
    report(w);
    S(o,h);
}

