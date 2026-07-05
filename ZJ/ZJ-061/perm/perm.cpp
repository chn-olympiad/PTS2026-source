//Believe Yourself.Believe It.
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
#define fi first
#define se second
#define mp make_pair
#define debug1(x) cerr<<(#x)<<"="<<(x)<<" "
#define debug2(x) cerr<<(#x)<<"="<<(x)<<"\n"
template<class T>
inline void operator += (vector<T>&pa,const T &pb){pa.emplace_back(pb);}
#include "perm.h"
int C;
void init(int c, int t){
    C=c;
}
constexpr int maxn=3e4+10;
int a[maxn],Q[maxn],ans[maxn],p[maxn],T[maxn];
bool vis[maxn];
struct node{int l,r,cl,cr;}lmt[maxn];
int tot=0;
inline void clear(int n){
    for(int i=0;i<n;i++){
        Q[i]=0,vis[i]=0,a[i]=0;p[i]=0;
    }
    for(int i=1;i<=tot;i++){
        lmt[i]=node{0,0,0,0};
    }
    tot=0;
}
int n;
inline int q(const int &l,const int &r){
    // assert(0<=l and r<n);
    if(l==0){
        if(vis[r])return Q[r];
        vis[r]=1;
        return Q[r]=query(l,r);
    }
    return query(l,r);
}
std::vector<int> perm(int N){
    n=N;
    clear(n);
    int l=0,r=n-1;
    while(l<=r){
        int mid=(l+r)>>1;
        if(q(0,mid)>0)r=mid-1;
        else l=mid+1;
    }
    //l is 0 idx
    int idx=l;
    ans[idx]=0;
    if(11<=C and C<=12){
        for(int i=idx+1;i<n;i++)q(0,i);
        int z=idx,Base=0;
        for(int i=idx;i<n;i++){
            while(Base<Q[i]-1)Base++,ans[--z]=Base;
            if(i==n-1)break;
            ans[i+1]=Q[i];Base++;
        }
        // for(int i=0;i<n;i++)cout<<ans[i]<<" ";
        // cout<<"\n";
        vector<int>rans(n);
        for(int i=0;i<n;i++)rans[i]=ans[i];
        return rans;
    }
    l=idx,r=idx;
    int Base=1;
    while(l!=0 or r!=n-1){
        // debug1(l);debug1(r);debug2(Base);
        //考虑 Base 在哪个方向
        int yl=l,yr=r;
        if(q(0,r)==Base){
            //Base 在 (r,n)
            r++;
            while(q(0,r)==Base)r++;
            //Base 在 r
            ans[r]=Base;
            //更新 lmt 和 Base
            int val=q(l,r);
            lmt[++tot]=node{yr+1,r-1,Base+1,val-1};
            //好好想想
            Base=val;
        }
        else{
            //Base 在 [0,l)
            l--;
            while((a[l]=q(l,r))==Base)l--;
            ans[l]=Base;
            lmt[++tot]=node{l+1,yl-1,Base+1,a[l]-1};
            Base=a[l];
        }
    }
    /*for(int i=0;i<n;i++){
        if(i==idx or ans[i]){
            debug1(i);debug2(ans[i]);
        }
    }
    for(int i=1;i<=tot;i++){
        debug1(lmt[i].l);debug1(lmt[i].r);debug1(lmt[i].cl);debug2(lmt[i].cr);
    }*/
    for(int i=0;i<n;i++){
        if(i==idx or ans[i])p[i]=tot+1;
    }
    int sum1=0,sum2=0;
    for(int i=1;i<=tot;i++){
        for(int j=lmt[i].l;j<=lmt[i].r;j++)p[j]=i;
        sum1+=lmt[i].r-lmt[i].l+1;
        sum2+=lmt[i].cr-lmt[i].cl+1;
    }
    // assert(sum1==sum2);
    // for(int i=0;i<n;i++)assert(p[i]);
    for(int i=0;i<n;i++)T[i]=i;
    sort(T,T+n,[](int pa,int pb){return p[pa]<p[pb];});
    int z1=1,z2=lmt[1].cl;
    for(int I=0;I<n;I++){
        int pos=T[I];
        if(p[pos]==tot+1)break;
        while(z2==lmt[z1].cr+1){
            z1++;z2=lmt[z1].cl;
        }
        // assert(z1<=tot);
        // assert(z1>=p[pos]);
        ans[pos]=z2;z2++;
    }
    // for(int i=0;i<n;i++)assert(ans[i] or i==idx);
    vector<int>rans(n);
    for(int i=0;i<n;i++)rans[i]=ans[i];
    return rans;
}
/*
g++ -std=gnu++14 -Wall -Wextra -Wshadow -Wconversion -fsanitize=address,undefined grader.cpp code.cpp -o code
*/