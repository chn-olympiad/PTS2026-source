#include "perm.h"
#include<bits/stdc++.h>

void init(int c, int t){
    return;
}
std::vector<int> perm(int n){
    int now=n,pos=-1;
    std::vector<int> p(n,-1),vis(n,0);
    for(int i=1;i<n;i++){
        int k=query(i,n-1);
        if(k<now){
            now=k;
            p[i-1]=k;
            if(!k){
                pos=i-1;
                break;
            }
        }
    }
    now=n;
    for(int i=n-2;i>=pos;i--){
        int k=query(0,i);
        if(k<now){
            now=k;
            p[i+1]=k;
        }
    }
    assert(pos>-1);
    for(int i=0;i<n;i++)if(p[i]!=-1)vis[p[i]]=1;
    int L=pos,R=pos;
    std::vector<int> pr=p,sf=p;
    pr[0]=p[0];
    for(int i=1;i<n;i++){
        pr[i]=(p[i]==-1?pr[i-1]:std::min(p[i],pr[i-1]));
    }
    sf[n-1]=p[n-1];
    for(int i=n-2;i>=0;i--){
        sf[i]=(p[i]==-1?sf[i+1]:std::min(p[i],sf[i+1]));
    }
    for(int i=0;i<n;i++)if(!vis[i]){
        while(L>=0&&p[L]!=-1)--L;
        while(R<n&&p[R]!=-1)++R;
        if(L>=0&&pr[L]<i)p[L]=i;
        else if(R<n&&sf[R]<i)p[R]=i;
        else assert(0);
    }
    return p;
}

