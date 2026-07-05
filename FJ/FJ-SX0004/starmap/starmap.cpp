#include "starmap.h"
#include<bits/stdc++.h>
#define pb emplace_back
#define all(x) x.begin(),x.end()
#define sz(x) ((int)x.size())
#define ll long long
using namespace std;
int cc;
void init(int c, int t) {
    cc=c;
    return;
}
const int N=510;
int mp[N][N];
namespace sub1{
    void optr(int x,int y)
    {
        mp[x][y]^=1;
        mp[y][x]^=1;
    }
   void solve(int n)
   {
        int ans=0;
        for(int i=1;i<=n;i++)
        {
            int s=0;
            for(int j=1;j<=n;j++) s^=mp[i][j];
            if(s==(n&1)) ans++;
        }
        ans=n*(n-1)/2-ans/2;
        report(ans);
       for(int i=n;i>=1;i--)
       {
           vector<int> s;
           for(int j=1;j<=n;j++){
               if(i!=j&&mp[i][j]==0) s.pb(j);
           }
           while(sz(s)>1)
           {
                int x=s.back(); 
                s.pop_back();
                int y=s.back();
                s.pop_back();
                invert({x,y,i});
                optr(x,i),optr(y,i),optr(x,y);
           }
       }
   }
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=n;j++) mp[i][j]=0;
    }
    for(int i=0;i<m;i++) mp[u[i]][v[i]]=mp[v[i]][u[i]]=1;
    if(k==3) sub1::solve(n);
}
