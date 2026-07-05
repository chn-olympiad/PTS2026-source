#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+5;
void init(int c, int t) {
    return;
}
int a[N],use[N],cur;
vector<int>g;
void work(int l,int r,int ls,int rs){
    if(l==r-1)return;
    if(l+1==r-1){
        while(cur>=0&&use[cur])--cur;
        a[l+1]=cur;
        return;
    }
    if(ls<rs){
        int p=query(l,r-2);
        if(p<rs){
            a[r-1]=p;
            use[p]=1;
            work(l,r-1,ls,p);
        }
        else{
            while(cur>=0&&use[cur])--cur;
            a[r-1]=cur;
            use[cur]=1;
            work(l,r-1,ls,rs);
        }
    }
    else{
        int p=query(l+2,r);
        if(p<ls){
            a[l+1]=p;
            use[p]=1;
            work(l+1,r,p,rs);
        }
        else{
            while(cur>=0&&use[cur])--cur;
            a[l+1]=cur;
            use[cur]=1;
            work(l+1,r,ls,rs);
        }
    }
}
std::vector<int> perm(int n) {//0---- n-1
    for(int i=0;i<n;++i)use[i]=0;
    cur=n-1;
    int p=query(0,n-2);
    a[n-1]=p;
    use[p]=1;
    int p2=query(1,n-1);
    a[0]=p2;
    //cout<<p2<<" "<<p<<"?????\n";
    use[p2]=1;
    work(0,n-1,p2,p);
    g.clear();
    for(int i=0;i<n;++i)g.emplace_back(a[i]);
    //for(int i=0;i<n;++i)cout<<a[i]<<" ";
    return g;
}
