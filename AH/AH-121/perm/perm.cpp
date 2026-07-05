#include "perm.h"
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    std::vector<int> a(n,0);
    int p0;
    int L=0,R=n-1;
    while(L<R){
        int mid=L+R>>1;
        if(query(0,mid)) R=mid;
        else L=mid+1;
    }
    p0=L;
    for(int i=1;i<n;i++){
        if(query(L,R)>i){
            for(int j=L;j<=R;j++){
                if(a[j]==0&&j!=p0){
                    a[j]=i;break;
                }
            }
            continue;
        }
        if(query(0,R)>i){
            int l=0,r=L-1;
            while(l<r){
                int mid=l+r+1>>1;
                if(query(mid,R)>i) l=mid;
                else r=mid-1;
            }
            a[l]=i;
            L=l;
        }
        else{
            int l=R+1,r=n-1;
            while(l<r){
                int mid=l+r>>1;
                if(query(L,mid)>i) r=mid;
                else l=mid+1;
            }
            a[l]=i;
            R=l;
        }
    }
    return a;
}
