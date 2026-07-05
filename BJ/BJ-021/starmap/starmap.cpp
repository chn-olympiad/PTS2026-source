#include<bits/stdc++.h>
#include"starmap.h"
#define up(i,l,r) for(int i=(l);i<=(r);++i)
#define down(i,l,r) for(int i=(l);i>=(r);--i)
#define pi pair<int,int>
#define p1 first
#define p2 second
#define m_p make_pair
#define pb push_back
#define eb emplace_back
using namespace std;
void init(int c, int t){}
bool e[505][505];
void starmap(int n, int m, int k, int p, std::vector<int> u,
std::vector<int> v){
    up(i,1,n)up(j,1,n)e[i][j]=0;
    up(i,0,m-1)e[u[i]][v[i]]=e[v[i]][u[i]]=1;
    vector<tuple<int,int,int> >ans;
    auto op=[&](int a,int b,int c){
        ans.eb(a,b,c);
        e[a][b]^=1,e[b][c]^=1,e[a][c]^=1;
        e[b][a]^=1,e[c][b]^=1,e[c][a]^=1;
    };
    up(i,1,n){
        vector<int>v;
        up(j,1,n)if(i!=j)if(!e[i][j])v.eb(j);
        while(v.size()>=2){
            int x=v.back();v.pop_back();
            int y=v.back();v.pop_back();
            op(i,x,y);
        }
    }
    int c=0;
    up(i,1,n)up(j,i+1,n)c+=e[i][j];
    report(c);
    for(auto [a,b,c]:ans)invert((vector<int>){a,b,c});
}