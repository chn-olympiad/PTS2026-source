#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

int f[100100],g[100100],ff[100100],gg[100100],used[100100];
void init(int c, int t) {
    return;
}
vector<int> perm(int n) {
    vector<int>a;
    a.resize(n);
    int w=0;
    f[n-1]=n;
    for (int i=n-2;i>=0;i--){
        f[i]=query(0,i);
        if(f[i]==0){w=i+1;break;}
    }
    // cerr<<w<<"@@\n";
    g[0]=n;
    for (int i=w;i>0;i--)g[i]=query(i,n-1);//,cerr<<i<<"!!"<<g[i]<<"\n";
    // cerr<<"$$$\n";
    for (int i=0;i<n;i++)a[i]=0,used[i]=0;
    used[0]=1;
    for (int i=w+1;i<n;i++)
    if(f[i]!=f[i-1]){
        a[i]=f[i-1];
        used[a[i]]=1;
    }
    for (int i=0;i<w;i++)
    if(g[i]!=g[i+1]){
        a[i]=g[i+1];
        used[a[i]]=1;
    }
    // for (int i=0;i<n;i++)
    // cerr<<a[i]<<" ";cerr<<"\n";
    int l=w-1,r=w+1;
    gg[0]=(a[0]==0?n:a[0]);
    for (int i=1;i<n;i++)
    gg[i]=min(gg[i-1],(a[i]==0?n:a[i]));
    ff[n-1]=(a[n-1]==0?n:a[n-1]);
    for (int i=n-2;i>=0;i--)
    ff[i]=min(ff[i+1],(a[i]==0?n:a[i]));
    for (int i=1;i<n;i++)
    if(!used[i]){
        while(l>=0&&a[l]!=0)l--;
        while(r<n-1&&a[r]!=0)r++;
        if(l>=0&&gg[l]<i)a[l]=i;//,cerr<<l<<"!!"<<i<<"\n";
        else a[r]=i;//,cerr<<r<<"###"<<i<<"\n";
    }
    // for (int i=0;i<n;i++)cerr<<a[i]<<" ";cerr<<"\n";
    return a;
}
