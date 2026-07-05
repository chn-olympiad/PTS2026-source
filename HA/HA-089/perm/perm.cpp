#include "perm.h"
#include<bits/stdc++.h>
#define ll long long
#define N 30005
#define pii pair<int,int>
#define x first
#define y second
using namespace std;
int id;
vector<int>res;
bool st[N];
void init(int c,int t){
    id=c;
    return;
}
int dfs(int l,int r){
    if(id>=9&&id<=10)return 0;
    if(l==r)return l;
    int mid=l+r>>1;
    if(query(l,mid)==0)return dfs(mid+1,r);
    else return dfs(l,mid);
}
vector<int>perm(int n){
    memset(st,0,sizeof st);
    set<int>s;
    res.clear();
    res.resize(n);
    int p0=dfs(0,n-1);
    int l=p0,r=p0;
    res[p0]=0;
    int now=1;
    while(l>0||r<n-1){
        int du=0;
        if(l>0&&!st[now])du=query(0,r);
        if(l>0&&!st[now]&&du>now){
            st[du]=1;
            while(1){
                l--;
                s.insert(l);
                auto cur=query(l,r);
                if(cur>now){
                    res[l]=now;
                    s.erase(l);
                    for(int i=now+1;i<cur;i++){
                        auto t=*s.begin();
                        res[t]=i;
                        s.erase(t);
                    }
                    now=cur;
                    break;
                }
            }
        }
        else{
            while(1){
                r++;
                s.insert(r);
                auto cur=query(l,r);
                if(cur>now){
                    res[r]=now;
                    s.erase(r);
                    for(int i=now+1;i<cur;i++){
                        auto t=*s.rbegin();
                        res[t]=i;
                        s.erase(t);
                    }
                    now=cur;
                    break;
                }
            }
        }
    }
    // for(auto it:res){
    //     cerr<<it<<' ';
    // }
    // cerr<<'\n';
    return res;
}
// int Tc=1;
// void solve(int cs){
//     if(!cs)return;
//     int a,b;
//     cin>>a>>b;
//     cout<<a+b<<'\n';
// }
// signed main(){
//     ios::sync_with_stdio(0);
//     cin.tie(0);cout.tie(0);
//     // cin>>Tc;
//     for(int cs=1;cs<=Tc;cs++){
//         solve(cs);
//     }
//     // cerr<<clock()*1.0/CLOCKS_PER_SEC<<'\n';
//     return 0;
// }