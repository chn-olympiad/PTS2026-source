#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int C,T;
int t[30005],s[30005];

void init(int c, int t) {
    C=c;T=t;
    return;
}
struct Node{
    int x,y;
}a[30005];
bool cmp(Node a,Node b){
    return a.x<b.x;
}
std::vector<int> perm(int n) {
    for(int i=0;i<n;i++) t[i]=-1;
    int l,r,lt,rt,tmp;
    int cnt=0;
    l=0,r=n-1;
    lt=query(1,n-1),rt=query(0,n-2);
    t[lt]=l;
    t[rt]=r;
    for(;l<r-1;){
        if(lt>rt){
            l++;
            tmp=query(l+1,r);
            if(tmp<lt) t[tmp]=l,lt=tmp;
            else a[++cnt].x=lt,a[cnt].y=l;
        }
        else{
            r--;
            tmp=query(l,r-1);
            if(tmp<rt) t[tmp]=r,rt=tmp;
            else a[++cnt].x=rt,a[cnt].y=r;
        }
    }
    sort(a+1,a+cnt+1,cmp);
    cnt=0;
    for(int i=0;i<n;i++){
        if(t[i]==-1) t[i]=a[++cnt].y;
        s[t[i]]=i;
    }
    vector<int> ans;
    for(int i=0;i<n;i++) ans.push_back(s[i]);
    return ans;
}
