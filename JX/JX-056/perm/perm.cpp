#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

#define rep(i,l,r) for(int i=(l);i<=(r);++i)
#define per(i,l,r) for(int i=(r);i>=(l);--i)
#define pr pair<int,int>
#define fi first
#define se second
#define pb push_back
#define all(x) (x).begin(),(x).end()
#define bg(x) (x).begin()
#define ed(x) (x).end()
#define sz(x) (int)(x).size()

#define N 30010
// #define int long long

int id,n;
unordered_map<int,int>que;

void init(int c,int t){
    id=c;
    return;
}

inline int findz(int l,int r){
    int ans=0;
    while(l<=r){
        int mid=(l+r)>>1;
        int re=query(0,mid);
        que[mid]=re;
        if(re){
            ans=mid;
            r=mid-1;
        }
        else{
            l=mid+1;
        }
    }
    return ans;
}

inline int qry(int l,int r){
    if(l==0&&que.count(r)){
        return que[r];
    }
    return query(l,r);
}

inline vector<int> sol1(){
    int l=findz(0,n-1),r=l,val=1,now=1;
    vector<int>ans(n,0);
    vector<bool>vis(n+1,0);
    vis[0]=1;

    vector<int>ve;

    while(val<n&&now<n){
        if(vis[now]){
            now++;
            continue;
        }

        int jud=0;
        if(l==0){
            jud=n;
        }
        else if(r==n-1){
            jud=val;
        }
        else{
            jud=qry(l,n-1);
        }

        if(jud>val){
            int re=val,i=r;
            while(re==val){
                i++;
                ve.pb(i);
                re=qry(l,i);
            }
            ve.pop_back();
            ans[i]=now;
            vis[now]=1;

            rep(x,now+1,re-1){
                ans[ve.back()]=x;
                vis[x]=1;
                ve.pop_back();
            }
            r=i;
            val=re;
        }
        else{
            int re=val,i=l;
            while(re==val){
                i--;
                ve.pb(i);
                re=qry(i,r);
            }
            ve.pop_back();
            ans[i]=now;
            vis[now]=1;

            rep(x,now+1,re-1){
                ans[ve.back()]=x;
                vis[x]=1;
                ve.pop_back();
            }
            l=i;
            val=re;
        }
    }
    return ans;
}

inline vector<int> sol2(){
    vector<int>ans(n,0);
    vector<int>ve;
    vector<bool>vis(n+1,0);
    vis[0]=1;
    int las=1,now=1;

    rep(i,1,n-1){
        int re=qry(0,i);

        while(vis[now]){
            now++;
        }
        if(now>n-1){
            break;
        }

        if(re>las){
            ans[i]=now;
            vis[now]=1;

            rep(x,now+1,re-1){
                ans[ve.back()]=x;
                vis[x]=1;
                ve.pop_back();
            }
            las=re;
        }
        else{
            ve.pb(i);
        }
    }
    return ans;
}

inline vector<int> sol3(){
    vector<int>ans(n,0);
    int l=findz(0,n-1),r=l,now=1;

    while(l>0||r<n-1){
        if(l==0){
            ans[++r]=now++;
            continue;
        }
        if(r==n-1){
            ans[--l]=now++;
            continue;
        }
        int jud=qry(l,r+1);
        if(jud==now+1){
            ans[++r]=now++;
        }
        else{
            ans[--l]=now++;
        }
    }
    return ans;
}

inline vector<int> sol(){
    int mid=findz(0,n-1);
    vector<int>ans(n,0);
    vector<int>vis(n+1,0);
    vector<pr>mem(n+1,(pr){-1,-1});
    vis[0]=1;
    vector<int>ve;

    if(mid<n-1){
        int las=qry(0,mid);
        rep(i,mid+1,n-1){
            int re=qry(0,i);
            if(re>las){
                mem[i]={las+1,re-1};
                ans[i]=las;
                vis[las]=1;
                las=re;
            }
        }
    }
    if(mid>0){
        int las=qry(mid,n-1);
        per(i,0,mid-1){
            int re=qry(i,n-1);
            if(re>las){
                mem[i]={las+1,re-1};
                ans[i]=las;
                vis[las]=1;
                las=re;
            }
        }
    }

    if(mid<n-1){
        rep(i,mid+1,n-1){
            if(~mem[i].fi){
                rep(x,mem[i].fi,mem[i].se){
                    if(vis[x]){
                        continue;
                    }
                    if(ve.empty()){
                        break;
                    }
                    vis[x]=1;
                    ans[ve.back()]=x;
                    ve.pop_back();
                }
            }
            else{
                ve.pb(i);
            }
        }
    }
    if(mid>0){
        per(i,0,mid-1){
            if(~mem[i].fi){
                rep(x,mem[i].fi,mem[i].se){
                    if(vis[x]){
                        continue;
                    }
                    if(ve.empty()){
                        break;
                    }
                    vis[x]=1;
                    ans[ve.back()]=x;
                    ve.pop_back();
                }
            }
            else{
                ve.pb(i);
            }
        }
    }

    return ans;
}

vector<int> perm(int len){
    n=len;
    que.clear();

    // return sol();
    if(id<=8||id>=13){
        // return sol1();
        return sol();
    }
    else if(id==9||id==10){
        return sol2();
    }
    else if(id==11||id==12){
        return sol3();
    }

    vector<int>ans(n,0);
    return ans;
}

/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static -Wall -Wextra -Wshadow
*/