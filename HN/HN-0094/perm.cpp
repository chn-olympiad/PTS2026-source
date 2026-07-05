#include "perm.h"
using namespace std;
void init(int c, int t) {
    return;
}
int a[100005];
int f[100005];
int find(int x){
    if(f[x]==x){
        return x;
    }
    return f[x]=find(f[x]);
}
void merge(int x,int y){
    x=find(x);
    y=find(y);
    if(x==y){
        return;
    }
    f[x]=y;
}
std::vector<int> perm(int n) {
    for(int i=0;i<=n;i++){
        f[i]=i;
        a[i]=0;
    }
    int l=0,r=n-1,ans=n-1;
    while(l<=r){
        int mid=(l+r)/2;
        if(query(0,mid)==0){
            l=mid+1;
        }else{
            r=mid-1;
            ans=mid;
        }
    }
    int weil=ans,weir=ans;
    a[weil]=0;
    merge(weil,weil+1);
    int Max=0;
    for(int i=1;i<=n-1;i++){
        if(Max>i){
            int id=find(weil);
            a[id]=i;
            merge(id,id+1);
            continue;
        }
        Max=max(Max,query(weil,weir));
        if(Max>i){
            int id=find(weil);
            a[id]=i;
            merge(id,id+1);
        }else if(query(0,weir)>i){
            int l=0,r=weil-1,ans=0;
            while(l<=r){
                int mid=(l+r)/2;
                if(query(mid,weir)>i){
                    ans=mid;
                    l=mid+1;
                }else{
                    r=mid-1;
                }
            }
            weil=ans;
            a[weil]=i;
            merge(weil,weil+1);
        }else{
            int l=weir+1,r=n-1,ans=n-1;
            while(l<=r){
                int mid=(l+r)/2;
                if(query(weil,mid)>i){
                    ans=mid;
                    r=mid-1;
                }else{
                    l=mid+1;
                }
            }
            weir=ans;
            a[weir]=i;
            merge(weir,weir+1);
        }
    }
    vector<int> vec;
    for(int i=0;i<=n-1;i++){
        vec.push_back(a[i]);
    }
    return vec;
}
