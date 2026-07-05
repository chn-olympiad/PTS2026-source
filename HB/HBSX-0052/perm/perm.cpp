#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N = 3e4+10;
int a[N];
bool vis[N];
void init(int c,int t){
    return;
}
vector<int>  perm(int n){
    for(int i = 0;i<n;i++)a[i] = -1;
    for(int i = 0;i<n;i++)vis[i] = 0;
    int nl = 0,nr = n-1;
    while(nl<nr){
        int mid = (nl+nr)>>1;
        if(query(nl,mid)>0)nr = mid;
        else nl = mid+1;
    }
    a[nl] = 0;
    vis[0] = 1;
    int l = nl,r = nr;
    int now = 1;
    while(l!=0||r!=n-1){
        if(l!=r){
            int x = query(l,r);
            if(x>now){
                int k = now;
                for(int i = l;i<=r;i++){
                    if(a[i]==-1){
                        a[i] = k;
                        vis[k] = 1;
                        k++;
                        if(k>=x)break;
                    }
                }
                now = x;
                continue;
            }
        }
        int tmp = query(0,r);
        if(tmp>now){
            nl = 0,nr = l-1;
            while(nl<nr){
                int mid = (nl+nr+1)>>1;
                if(query(mid,r)>now)nl = mid;
                else nr = mid-1;
            }
            l = nl;a[nl] = now;
            vis[now] = 1;
        }
        else{
            nl = r+1,nr = n-1;
            while(nl<nr){
                int mid = (nl+nr)>>1;
                if(query(l,mid)>now)nr = mid;
                else nl = mid+1;
            }
            r = nr,a[nr] = now;
            vis[now] = 1;
        }
        now++;
    }
    int j = 0;
    for(int i = 0;i<n;i++){
        if(a[i]==-1){
            while(vis[j])j++;
            a[i] = j;
            j++;
        }
    }
    vector<int>e;
    e.clear();
    for(int i = 0;i<n;i++)e.push_back(a[i]);
    return e;
}

