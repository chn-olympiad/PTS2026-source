#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int testid,L,R,val,last;
int m;
int vis[30005];
stack<int> emp;
void init(int c,int t){
    testid = c;
    return;
}
int find(int wl,int wr,int k,int fl = 0,int fr = 0,int way = 0){
    int l = wl;
    int r = wr;
    int mid;
    if(way == 0){
        while(l < r){
            mid = (l+r)/2;
            int v = query(fl,mid);
            if(v <= k) l = mid+1;
            else r = mid;
        }
        m = query(fl,r);
        return r;
    }
    if(way == 1){
        while(l < r){
            mid = (l+r+1)/2;
            int v = query(mid,fr);
            if(v <= k) r = mid-1;
            else l = mid;
        }
        m = query(l,fr);
        return l;
    }
    return -1;
}
vector<int> perm(int n){
    vector<int> ans;
    for(int i=0;i<n;i++)vis[i] = -1;
    L = R = 0;
    if(9 <= testid and testid <= 10){
        vis[0] = val = 0;
        last = 1;
        for(int i=1;i<n;i++){
            vis[i] = query(0,i);
            if(vis[i] != last){
                last = vis[i];
                vis[i] = ++val;
                while(val < last-1){
                    L++;
                    if(vis[L] == -1)vis[L] = ++val;

                }
            }
            else vis[i] = -1;
        }
        vis[0] = 0;
        for(int i=0;i<n;i++)ans.push_back(vis[i]);
        return ans;
    }
    else if(11 <= testid and testid <= 12){
        L = R = find(0,n-1,0);
        val = 0;
        vis[L] = 0;
        if(L == 0){
            for(int i=0;i<n;i++) vis[i] = i;
        }
        if(L == n-1){
            for(int i=0;i<n;i++) vis[i] = n-i-1;
        }
        else{
            for(int i=1;i<n;i++){
                int nxt = query(L,R+1);
                if(nxt == val+1) vis[--L] = ++val;
                else vis[++R] = ++val;
                if(L == 0){
                    for(int i=R+1;i<n;i++)vis[i] = ++val;
                    break;
                }
                if(R == n-1){
                    for(int i=L-1;i>=0;i--)vis[i] = ++val;
                    break;
                }
            }
        }
        for(int i=0;i<n;i++)ans.push_back(vis[i]);
        return ans;
    }
    L = 0;
    R = n-1;
    L = R = find(0,n-1,0);
    val = 0;
    vis[L] = 0;
    last = 1;
    while(!emp.empty())emp.pop();
    for(val;val<n-1;){
        if(R == n-1 or query(L,n-1) == last){
            int v = find(0,L-1,val+1,L,R,1);
            vis[v] = ++val;
            for(int i=v+1;i<=L;i++){
                if(vis[i] == -1)emp.push(i);
            }
            L = v;
        }
        else{
            int v = find(R+1,n-1,val+1,L,R,0);
            vis[v] = ++val;
            for(int i=R+1;i<=v;i++){
                if(vis[i] == -1)emp.push(i);
            }
            R = v;
        }
        while(val < m-1){
            int v = emp.top();
            vis[v] = ++val;
            emp.pop();
        }
        last = m;
    }
    for(int i=0;i<n;i++){
        ans.push_back(vis[i]);
    }
    return ans;
}