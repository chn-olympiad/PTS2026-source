#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
const int N=3e4+55;
int n,a[N],fir[N],sf[N],bz[N];
multiset<int> S;
int mx[N],p[N];
bool cmp(int x,int y){
    return mx[x]<mx[y];
}
std::vector<int> perm(int nn) {
    n=nn;
    for(int i=0;i<n;i++){
        fir[i]=0; sf[i]=0; a[i]=-1;
        bz[i]=0;
        mx[i]=0;
    }
    for(int i=0;i<n;i++){
        if(i==n-1) fir[i]=0;
        else{
            fir[i]=query(i+1,n-1);
        }
        if(!fir[i]) break;
    }
    int ps=-1;
    for(int i=0;i<n;i++){
        if(fir[i]==0){
            ps=i;
            break;
        }
    }
    for(int i=n-1;i>=0;i--){
        if(i<=ps){
            sf[i]=0; continue;
        }
        if(i==0) sf[i]=0;
        else sf[i]=query(0,i-1);
    }
    // for(int i=0;i<n;i++) cout<<fir[i]<<" "; puts("");
    // for(int i=0;i<n;i++) cout<<sf[i]<<" "; puts("");
    a[0]=fir[0]; a[n-1]=sf[n-1];
    for(int i=1;i<n;i++){
        if(fir[i]!=fir[i-1]) a[i]=fir[i];
        else mx[i]=max(mx[i],fir[i]);
    }
    for(int i=n-2;i>=0;i--){
        if(sf[i]!=sf[i+1]) a[i]=sf[i];
        else mx[i]=max(mx[i],sf[i]);
    }
    for(int i=0;i<n;i++){
        if(a[i]!=-1) bz[a[i]]=1;
    }
    int cnt=0;
    for(int i=0;i<n;i++){
        if(a[i]==-1) p[++cnt]=i;
    }
    sort(p+1,p+1+cnt,cmp);
    S.clear();
    for(int i=0,j=1;i<n;i++){
        if(!bz[i]){
            a[p[j]]=i;
            // cerr<<p[j]<<": "<<mx[p[j]]<<" "<<i<<"??\n";
            // assert(i>=mx[p[j]]);
            j++;
        }
    }
    // for(int i=0;i<n;i++) cout<<a[i]<<" "; puts("");
    vector<int> ans; ans.clear();
    for(int i=0;i<n;i++){
        ans.push_back(a[i]);
    }
    return ans;
}
/*
ti yi: 
query(l,r)=min p[i] (i<l huo i>r)
fu yuan query(p,l,r)=query(q,l,r) de q
1.pre min de wei zhi,val
2.sf min de wei zhi,val
zhi xu man zu pre min,sf min dou he fa ji ke
zhi jie ba pre min,sf min tian le,sheng xia de bu guan

xian zhi:
1.a[i]!=-1: ;
2.a[i]==-1:
bi hou mian de a da
cong zhong jian wang liang ce tian
*/