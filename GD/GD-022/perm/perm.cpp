#include<bits/stdc++.h>
#include "perm.h"
#define eb emplace_back
#define rg(x) x.begin(),x.end()
#define pii pair<int,int>
#define per(i,a,b) for(int i=(a);i>=(b);i--)
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
using namespace std;

int qry(int l, int r){
    if(l>r) return 0;
    return query(l,r);
    // cerr<<l<<' '<<r<<'\n';
    // int x;cin>>x;return x;
}
void init(int c,int t){

}
std::vector<int> perm(int n){
    vector<int> a(n,-1),vis(n+3,0);
    int lst=n,p=-1;
    per(i,n-2,-1){
        int x=qry(0,i);
        if(x!=lst) a[i+1]=x,vis[x]=1,lst=x;
        if(!x){p=i+1;break;}
    }
    lst=n;
    rep(i,1,p){
        int x=qry(i,n-1);
        if(x!=lst) a[i-1]=x,vis[x]=1,lst=x;
    }
    vector<int> v;
    vector<tuple<int,int,int>> g;
    rep(i,0,n-1)if(!vis[i]) v.eb(i);
    rep(i,1,p-1)if(a[i]==-1){
        int j=i;
        while(j+1<p&&a[j+1]==-1) j++;
        g.eb(a[i-1],i,j);
        i=j;
    }
    per(i,n-2,p+1)if(a[i]==-1){
        int j=i;
        while(j-1>p&&a[j-1]==-1) j--;
        g.eb(a[i+1],j,i);
        i=j;
    }
    sort(rg(g),greater<tuple<int,int,int>>());
    for(auto [x,l,r]:g){
        // cerr<<"s  "<<l<<' '<<r<<'\n';
        rep(i,l,r){
            a[i]=v.back(),v.pop_back();
            // assert(a[i]>x);
        }
    }
    return a;
}
// signed main(){
//     ios::sync_with_stdio(0);cin.tie(0),cout.tie(0);
//     vector<int> v=perm(6);
//     for(int x:v) cerr<<x<<' ';
//     return 0;
// }
