#include<bits/stdc++.h>
#include "perm.h"

#define rep(i,n) for(int i=0;i<n;i++)
#define forn(i,a,n) for(int i=a;i<n;i++)
#define ford(i,n) for(int i=n-1;i>=0;i--)
#define vi vector<int>
#define fr first
#define se second
#define pii pair<int,int>
#define pb push_back
#define sz(s) (int)(s.size())
#define all(s) s.begin(),s.end()
// #define int long long
#define re return
using namespace std;
void init(int c, int t) {
    return;
}
vi res;
bool vis[30010];
vi perm(int n){
    rep(i,n+1)vis[i]=0;
    res.clear();
    res.resize(n,-1);
    int l=0,r=n-1;
    int lst=n;
    bool f=0;
    int pos=-1;
    while(l<r&&r>pos){
        if(!f){
            l++;
            int now=query(l,r);
            if(now==0){
                l--;
                res[l]=0;
                vis[0]=1;
                f=1;
                pos=l;
                l=0;
                lst=n;
                continue;
            }
            if(now==lst)continue;
            res[l-1]=now;vis[now]=1;lst=now;continue;
        }
        // cout<<pos<<" "<<l<<" "<<r<<"\n";
        r--;
        int now=query(l,r);
        if(now==lst)continue;
        res[r+1]=now;
        vis[now]=1;lst=now;
        // cout<<r+1<<" "<<now<<"\n";
    }
    if(pos==-1)res[l]=0;
    int now=n-1;
    l=0,r=n-1;
    while(l<r){
        if(res[l]>res[r]){
            int nxt=l+1;
            while(res[nxt]==-1){
                while(vis[now])now--;
                vis[now]=1;
                res[nxt]=now;
                nxt++;
            }
            l=nxt;
        }else{
            int nxt=r-1;
            while(res[nxt]==-1){
                while(vis[now])now--;
                vis[now]=1;
                res[nxt]=now;
                nxt--;
            }
            r=nxt;
        }
    }
    // rep(i,n){
    //     cout<<res[i]<<" ";
    // }
    re res;
}
