#include <bits/stdc++.h>
#include "starmap.h"

using namespace std;

const int N = 20;
bool e[N][N],g[N][N];
void init(int c,int y){return;}
mt19937 rnd;
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
    memset(e,0,sizeof(e));
    vector <int> anse;
    int ansv=m;
    for(int i=0;i<m;i++)e[u[i]][v[i]]=e[v[i]][u[i]]=1;
    vector <int> state;
    for(int i=1;i<1<<n;i++){if(__builtin_popcount(i)==k)state.push_back(i);}
    int T=5000;
    while(T--)
    {
        int cur=m;
        memcpy(g,e,sizeof(g));
        shuffle(state.begin(),state.end(),rnd);
        vector <int> op;
        for(auto v:state)
        {
            vector <int> vec;
            op.push_back(v);
            if(op.size()>p)break;
            for(int i=0;i<n;i++)
            {
                if(((v>>i)&1)==1)
                {
                    vec.push_back(i+1);
                }
            }
            for(int i=0;i<vec.size();i++)
            {
                for(int j=i+1;j<vec.size();j++)
                {
                    int x=vec[i],y=vec[j];
                    if(g[x][y])
                    {
                        cur--;
                        g[x][y]=g[y][x]=0;
                    }
                    else
                    {
                        cur++;
                        g[x][y]=g[y][x]=1;
                    }
                }
            }
            if(cur>ansv)
            {
                ansv=cur;
                anse=op;
            }
        }
    }
    report(ansv);
    for(auto v:anse)
    {
        vector <int> vec;
        for(int i=0;i<n;i++)
        {
            if((v>>i)&1)vec.push_back(i+1);
        }
        invert(vec);
    }
}