#include "perm.h"
#include <bits/stdc++.h>

#define ll long long
#define i128 __int128
#define vei vector<int>
#define pii pair<int,int>
#define pq priority_queue
#define pb push_back
#define fi first
#define se second
#define ub upper_bound
#define lb lower_bound
#define In(x) freopen(x".in","r",stdin)
#define Out(x) freopen(x".out","w",stdout)
#define File(x) (In(x),Out(x))
using namespace std;
const int N=3e4+5;
int p[N];
bool vis[N];
vector <int> ve[N];
void init(int c,int t){
    return;
}
std::vector<int> perm(int n){
    for(int i=0;i<n;i++) p[i]=-1,ve[i].clear(),vis[i]=0;
    int pos=n-1;
    for(int i=0,las=n;i<n-1;i++){
        int res=query(i+1,n-1);
        if(res==las) ve[res].pb(i);
        else p[i]=las=res,vis[res]=1;
        if(res==0) {pos=i;break;}
    }
    if(pos==n-1) p[pos]=0,vis[0]=1;
    for(int i=n-1,las=n;i>pos;i--){
        int res=query(0,i-1);
        if(res==las) ve[res].pb(i);
        else p[i]=las=res,vis[res]=1;
    }
    pos=n-1;
    for(int i=n-1;i>=0;i--){
        for(auto j:ve[i]){
            while(pos>=0&&vis[pos]) pos--;
            p[j]=pos;
            vis[pos]=1;
        }
    }
    vector <int> ans;
    for(int i=0;i<n;i++) ans.pb(p[i]);
    return ans;
}
/*
ulimit -v 1024000
ulimit -s 1024000
g++ -std=c++14 -O2 -static -Wall -Wextra -Wshadow grader.cpp perm.cpp -o perm
perm <perm1.in
*/