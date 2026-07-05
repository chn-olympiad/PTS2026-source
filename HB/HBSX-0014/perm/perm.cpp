#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+5;
#define pii pair<int,int>
#define mpr make_pair

int C;

void init(int c, int t) {
    C=c;
    return;
}

int ans[N],cnt,n;
bool vis[N];
pii a[N];

void solve1(){
    int p0=0;
    for(int i=n-1,lst=0;i>0;--i){
        int v=query(0,i-1);
        if(v){
            if(v==lst)
                a[++cnt]=mpr(v,i);
            else
                vis[v]=1,
                ans[i]=v,
                lst=v;
        }
        else{
            p0=i;
            break;
        }
    }
    for(int i=0,lst=0;i<p0;++i){
        int v=query(i+1,n-1);
        if(v==lst)
            a[++cnt]=mpr(v,i);
        else
            vis[v]=1,
            ans[i]=v,
            lst=v;
    }
    ans[p0]=0;vis[0]=1;
    sort(a+1,a+cnt+1);
    for(int i=1,j=0;j<n;++j){
        if(!vis[j]){
            ans[a[i++].second]=j;
        }
    }
}

std::vector<int> perm(int n) {
    cnt=0;::n=n;
    for(int i=0;i<n;++i)
        vis[i]=0;
    solve1();
    vector<int> an;
    for(int i=0;i<n;++i)an.push_back(ans[i]);
    return an;
}
