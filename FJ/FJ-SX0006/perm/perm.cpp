#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c, int t){
    return ;
}

int L,R, Lv,Rv;
int cur[30004], tag[30004];
int cnt[30004];
int w[30004], T1;
std::vector<int> perm(int n){
    vector<int> ans(n);
    memset(cur,0,sizeof(cur)); 
    memset(tag,-1,sizeof(tag));
    memset(cnt,0,sizeof(cnt));
    L=0, R=n-1; Lv=query(L,R-1), Rv=query(L+1,R); cur[0]=n;
    for (int i=1;i<n;i++){
        // printf("%d %d %d %d>\n",L,R,Lv,Rv);
        if (Lv>Rv){
            R--, cur[i]=Lv, tag[i]=0;
            if (L<R) Lv=query(L,R-1);
        }else if (Rv>Lv){
            L++, cur[i]=Rv, tag[i]=1;
            if (L<R) Rv=query(L+1,R);
        }
    }
    for (int i=0;i<n;i++) cnt[cur[i]]++;
    T1=0;
    for (int i=1;i<n;i++)
        if (!cnt[i]) w[++T1]=i;
    int p=1;
    ans[L]=0;
    for (int i=n-1;i>=1;i--){
        if (tag[i]==0){
            if (cur[i-1]==cur[i]) ans[++R]=w[p++];
            else ans[++R]=cur[i];
        }
        if (tag[i]==1){
            if (cur[i-1]==cur[i]) ans[--L]=w[p++];
            else ans[--L]=cur[i];
        }
    }
    // for (int x:ans) printf("%d ",x); puts(">>>");
    return ans;//
}
