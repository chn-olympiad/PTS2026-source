#include<iostream>
#include<vector>
#include<queue>
#include<map>
#include "perm.h"
#define ls (x<<1)
#define rs (x<<1|1)
#define rep(i,l,r) for(int i=(l);i<=(r);i++)
#define per(i,l,r) for(int i=(l);i>=(r);i--)
using namespace std;
const int maxn=3e4+5;
int ans[maxn],pre[maxn],suf[maxn],ic;
typedef pair<int,int> pr;
void init(int c, int t) {
    ic=c;
    return;
}
inline int nqr(int l,int r,map<pr,int> &mp){
    // return query(l-1,r-1);
    pr p=make_pair(l,r);
    if(mp.find(p)==mp.end())return mp[p]=query(l-1,r-1);
    else return mp[p];
}
inline int chkmin(int l,int r){
    return min(suf[l],pre[r]);
}
std::vector<int> perm(int n){
    map<pr,int> mp;
    queue<int> q;
    int l,r,cur=1;
    mp[make_pair(1,n)]=n;
    per(v1,n,1){
        pre[v1]=nqr(1,v1,mp);
        if(!pre[v1]){
            l=v1+1;
            rep(v2,1,v1)pre[v1]=0;
            break;
        }
    }
    // cout<<l<<endl;
    rep(v1,1,n)suf[v1]=v1>l?0:nqr(v1,n,mp);
    ans[r=l]=0;
    while(l>1||r<n){
        int cur=chkmin(l,r);
        rep(v1,1,max(n-r,l-1)){
            if(l-v1>=1&&chkmin(l-v1,r)>cur){
                ans[l-v1]=cur;
                rep(v2,l-v1+1,l-1)q.push(v2);
                rep(v2,cur+1,chkmin(l-v1,r)-1){
                    ans[q.front()]=v2;
                    q.pop();
                }
                l-=v1;
                break;
            }
            if(r+v1<=n&&chkmin(l,r+v1)>cur){
                ans[r+v1]=cur;
                rep(v2,r+1,r+v1-1)q.push(v2);
                rep(v2,cur+1,chkmin(l,r+v1)-1){
                    ans[q.front()]=v2;
                    q.pop();
                }
                r+=v1;
                break;
            }
        }
    }
    vector<int> res;
    rep(v1,1,n){
        res.push_back(ans[v1]);
        // cout<<ans[v1]<<' '; 
    }
    // cout<<endl;
    return res;
}