#include <bits/stdc++.h>
#include "starmap.h"
//g++ grader2.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
//g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
using namespace std;
void init(int c,int t){return;}
const int maxn=2e5+10;
const int inf=1e9;
const int maxm=(1<<18)+10;
int n,m,k,lim,xx[maxn],yy[maxn],deg[maxn],E[510][510];
set<int> s[maxn];
inline void rev(int x,int y)
{
    if(!E[x][y])s[x].erase(y),s[y].erase(x);
    else s[x].insert(y),s[y].insert(x);
    E[x][y]^=1;E[y][x]^=1;
}
int S[maxm],tot,tmp[maxn],siz;
inline int sol_st(int st)
{
    siz=0;
    for(int i=0;i<n;i++)if(st&(1<<i))tmp[++siz]=i+1;
    int co=0;
    for(int i=1;i<=siz;i++)
    {
        for(int j=i+1;j<=siz;j++)
        {
            if(!E[tmp[i]][tmp[j]])co++;
            else co--;
        }
    }
    if(co<0)return 0;
    for(int i=1;i<=siz;i++)
    {
        for(int j=i+1;j<=siz;j++)
        {
            E[tmp[i]][tmp[j]]^=1;
            E[tmp[j]][tmp[i]]^=1;
        }
    }
    return 1;
}
void starmap(int N,int M,int K,int LIM,vector<int> uu,vector<int> vv)
{
    n=N;m=M;k=K;lim=LIM;for(int i=0;i<m;i++)xx[i+1]=uu[i],yy[i+1]=vv[i];
    fill(deg,deg+n+1,0);for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)E[i][j]=0;
    for(int i=1;i<=m;i++)deg[xx[i]]++,deg[yy[i]]++,E[xx[i]][yy[i]]=E[yy[i]][xx[i]]=1;
    //calcans
    if(k&1)
    {
        int ans=0;
        for(int i=1;i<=n;i++)
        {
            //printf("deg:%d\n",deg[i]);
            if(((n-1)&1)!=(deg[i]&1))ans+=(n-2);
            else ans+=(n-1);
        }
        int edg=k*(k-1)/2,pre=m,aft=ans/2;
        if(edg%2==0 && ((pre&1)!=(aft&1)))
        {
            if(ans==n*(n-1))report(ans/2-3);
            else report(ans/2-1);
        }
        else report(ans/2);
    }
    else
    {
        int edg=k*(k-1)/2,pre=m,aft=n*(n-1)/2;
        if((edg&1) || ((pre&1)==(aft&1)))report(aft);
        else report(aft-1);
    }
    //solve plan
    if(k==3)
    {
        for(int i=1;i<=n-2;i++)
        {
            vector<int> bad;
            for(int j=1;j<=n;j++)if(j!=i && !E[i][j])bad.push_back(j);
            if((int)bad.size()>=2)
            {
                for(int k=0;k<(int)bad.size()-1;k+=2)invert({i,bad[k],bad[k+1]}),rev(i,bad[k]),rev(i,bad[k+1]),rev(bad[k],bad[k+1]);
            }
        }
        for(int i=1;i<=n;i++)
        {
            s[i].clear();
            for(int j=1;j<=n;j++)if(i!=j && !E[i][j])s[i].insert(j);
        }
        while(1)
        {
            int fl=0;
            for(int i=1;i<=n;i++)
            {
                if((int)s[i].size()<2)continue;
                fl=1;
                while((int)s[i].size()>=2)
                {
                    auto it=s[i].begin();auto it2=it;it2++;
                    int x=(*it),y=(*it2);
                    invert({i,x,y});rev(i,x);rev(i,y);rev(x,y);
                }
            }
            if(!fl)break;
        }
        return;
    }
}
/*
0 1
18 76 9 500
2 15
15 17
5 8
1 10
3 12
10 16
14 17
10 17
4 10
7 13
8 12
6 16
3 7
2 13
4 7
15 18
5 11
6 14
14 16
13 14
12 18
2 3
2 6
2 17
3 16
3 13
13 18
1 12
2 11
1 15
9 15
9 13
4 8
14 18
3 4
9 10
8 11
1 3
3 14
8 15
7 16
12 13
6 10
9 14
10 15
2 16
5 16
2 7
2 5
6 8
11 13
7 12
1 9
11 14
11 15
4 5
4 18
7 9
5 18
4 14
1 8
4 12
6 9
4 6
13 15
1 13
5 13
6 13
9 16
11 17
3 17
13 16
2 9
12 17
2 12
6 18
*/
