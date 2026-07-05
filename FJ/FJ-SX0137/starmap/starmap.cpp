#include "starmap.h"
#include<bits/stdc++.h>
#define ll long long
using namespace std;
int d[510];
int G[510][510];
vector<int> ss;
void init(int c, int t){return;}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v)
{
    for(register int i=1;i<=n;i++) d[i]=0;
    for(register int i=1;i<=n;i++)
        for(register int j=1;j<=n;j++)
            G[i][j]=0;
    for(register int i=0;i<m;i++) d[u[i]]++,d[v[i]]++,G[u[i]][v[i]]=G[v[i]][u[i]]=1;
    int sum=n*(n-1)/2;
    if(k&1)
    {
        int sss=0;
        for(register int i=1;i<=n;i++) if((d[i]&1)!=((n-1)&1)) sss++;
        sss/=2;
        sum-=sss;
        if(!((k-1)%4)&&((sum&1)!=(m&1))) sum--;
        report(sum);
    }
    else if(!(k%4))
    {
        if((sum&1)!=(m&1)) sum--;
        report(sum);
    }
    else report(sum);
    if(k==3)
    {
        for(register int i=1;i<=n;i++)
        {
            while(d[i]<n-2&&p)
            {
                int p1=0,p2=0;
                for(register int j=1;j<=n;j++)
                {
                    if(i==j) continue;
                    if(!G[i][j])
                    {
                        if(!p1) p1=j;
                        else if(!p2) p2=j;
                        else break;
                    }
                }
                ss.clear();
                ss.push_back(i),ss.push_back(p1),ss.push_back(p2);
                invert(ss);
                G[i][p1]=G[p1][i]=G[i][p2]=G[p2][i]=1;
                d[i]+=2,d[p1]++,d[p2]++;
                if(G[p1][p2]) G[p1][p2]=G[p2][p1]=0,d[p1]--,d[p2]--;
                else G[p1][p2]=G[p2][p1]=1,d[p1]++,d[p2]++;
                p--;
            }
        }
    }
}