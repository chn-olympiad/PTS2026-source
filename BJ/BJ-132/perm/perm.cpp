#include "perm.h"
#include <set>
#include <map>
#include <vector>
#include <cmath>

std::map<std::pair<int,int>, int> mp;
int tc;

void init(int c, int t){
    tc=c;
    return;
}
int iquery(int l, int r){
    if(mp.count({l,r}))return mp[{l,r}];
    return mp[{l,r}]=query(l,r);
}
std::vector<int> spsolve(int n){ // B
    std::vector<int> ans(n,-1);
    std::set<int> se;
    int l=0,r=n-1;
    while(l<=r){
        int mid=(l+r)/2;
        if(iquery(l,mid))r=mid-1;
        else l=mid+1;
    }
    r++; l=r; ans[l]=0;
    for(int i=1;i<n;i++){
        if(iquery(l-1,r)>i)l--,ans[l]=i;
        else r++,ans[r]=i;
    }
    return ans;
}
std::vector<int> perm(int n){
    mp.clear();
    if(tc==11||tc==12)return spsolve(n);
    std::vector<int> ans(n,-1);
    std::set<int> se;
    int l=0,r=n-1;
    while(l<=r){
        int mid=(l+r)/2;
        if(iquery(l,mid))r=mid-1;
        else l=mid+1;
    }
    r++; l=r; ans[l]=0;
    for(int i=1;i<n;i++){
        if(i!=1){
            int v=iquery(l,r);
            if(v>i){
                for(int j=i;j<v;j++)ans[*se.begin()]=j,se.erase(se.begin());
                i=v-1;
                continue;
            }
        }
        auto try1 = [&](){
        if(l<n-1&&iquery(l,n-1)>i){
            int L=r,R=n-1;
            for(int len=1;;len*=2)if(query(l,std::min(n-1,L+len))>i){
                L=std::min(n-1,L+len/2);
                R=std::min(R, L+len);
                break;
            }
            L++;
            while(L<=R){
                int mid=(L+R)/2;
                if(iquery(l,mid)>i)R=mid-1;
                else L=mid+1;
            }
            for(int j=r+1;j<=R;j++)se.insert(j);
            r=R+1; ans[r]=i;
            return true;
        }else return false;
        };
        auto try2 = [&]() -> bool{
        if(r&&iquery(0,r)>i){
            int R=l,L=0;
            for(int len=1;;len*=2)if(query(std::max(0,R-len),r)>i){
                R=std::max(0,R-len/2);
                L=std::max(0,R-len);
                break;
            }
            R--;
            //int L=0,R=l-1;
            while(L<=R){
                int mid=(L+R)/2;
                if(iquery(mid,r)>i)L=mid+1;
                else R=mid-1;
            }
            for(int j=L;j<l;j++)se.insert(j);
            l=L-1; ans[l]=i;
            return true;
        }else return false;
        };
        if(!try1())try2();
    }
    return ans;
}