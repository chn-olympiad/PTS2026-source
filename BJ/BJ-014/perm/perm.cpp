//why interactive? why no main? 10:47 E:100 happy AFO
#include "perm.h"
const int N=3e4+3;
int a[N],b[N],p,tl,tr,L[N],R[N],l,r,ll,rr,p1,p2;
void init(int c, int t) {return;}
std::vector<int> perm(int n) {
    for(int i=0;i<n;++i)a[i]=n,b[i]=0;
    p=tl=tr=0,b[0]=b[n-1]=n;
    for(int i=1;i<n;++i){
        b[i]=query(i,n-1);
        if(b[i]!=b[i-1]){
            a[i-1]=b[i],L[++tl]=i-1;
            if(a[i-1]==0){p=i-1;break;}
        }
    }--tl;
    for(int i=n-2;i>=p;--i){
        b[i]=query(0,i);
        if(b[i]!=b[i+1]){
            a[i+1]=b[i],R[++tr]=i+1;
            if(b[i]==1)break;
        }
    }l=r=ll=rr=p2=p;
    while(tl||tr){
        tl&&(!tr||a[L[tl]]<a[R[tr]])?p1=L[tl--]:p1=R[tr--];
        for(int i=a[p2]+1;i<a[p1];++i){
            bool F=0;
            while(!F&&l>ll)a[l-1]==n?a[--l]=i,F=1:--l;
            while(!F&&r<rr)a[r+1]==n?a[++r]=i,F=1:++r;
        }p1<p?ll=p1:rr=p1,p2=p1;
    }
    for(int i=a[p2]+1;i<n;++i){
        bool F=0;
        while(!F&&l>ll)a[l-1]==n?a[--l]=i,F=1:--l;
        while(!F&&r<rr)a[r+1]==n?a[++r]=i,F=1:++r;
    }std::vector<int>ans;
    for(int i=0;i<n;++i)ans.push_back(a[i]);
    return std::vector<int>{ans};
}
