#include <algorithm>
#include <fstream>
#include <bitset>
#include <vector>
#include <string>
#include <array>

#include "starmap.h"

#define fori(i,a,b)     for(int i=(a);i<=(b);i++)
#define fori0(i,a,b)    for(int i=(a);i<(b);i++)
#define ford(i,a,b)     for(int i=(a);i>=(b);i--)
#define rgany(a,l,r)    (a).begin()+(l),(a).begin()+(r)
#define rgall(a,l,r)    (a).begin(),(a).end()
#define rgcnt(a,n)      rgany(a,0,n)
#define rgo1(a,n)       rgany(a,1,(n)+1)

using namespace std;

int cnto;

void init(int c,int t)
{
}
void flip(vector<int> vu)
{
    if(!cnto)
        return;
    invert(vu),--cnto;
}
void flip2(vector<int> vu,vector<int> vv)
{
    while(!vv.empty())
        vu.push_back(vv.back()),vv.pop_back();
    flip(vu);
}
void starmap(int n,int m,int a,int maxo,vector<int> vu,vector<int> vv)
{
    cnto=maxo;
    array<bitset<501>,501> G;
    fori0(i,0,m)
        G[vu[i]].set(vv[i]),G[vv[i]].set(vu[i]);
    if(a==2)
    {
        report(n*(n-1)>>1);
        fori(i,1,n)
            fori(j,i+1,n)
                if(!G[i][j])
                    flip({i,j});
        return;
    }
    if(a==3)
    {
        int ans=0;
        fori(i,1,n)
            ans+=n-1-(G[i].count()+n+1&1);
        report(ans>>1);
        fori(i,1,n)
        {
            vector<int> vu0;
            fori(j,1,n)
                if(!G[i][j]&&i!=j)
                    vu0.push_back(j);
            while(vu0.size()>1)
            {
                int u=vu0.back();
                vu0.pop_back();
                int v=vu0.back();
                vu0.pop_back();
                flip({i,u,v});
                for(int k:{i,u,v})
                    for(int l:{i,u,v})
                        G[k].flip(l);
            }
        }
        return;
    }

    if(!(a&3))
    {
        int ans=n*(n-1)>>1;
        report(ans-(ans+m&1));
    }
    else if((a&3)==1)
    {
        int ans=0;
        fori(i,1,n)
            ans+=n-1-(G[i].count()+n+1&1);
        ans>>=1;
        if(ans+m&1)
            ans-=(ans==n*(n-1)>>1?3:1);
        report(ans);
    }
    else if((a&3)==2)
    {
        report(n*(n-1)>>1);
    }
    else
    {
        int ans=0;
        fori(i,1,n)
            ans+=n-1-(G[i].count()+n+1&1);
        report(ans>>1);
    }
}
