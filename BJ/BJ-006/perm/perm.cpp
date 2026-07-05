#include"perm.h"

int TID; 
void init(int c,int t){
    TID=c;
    return;
}

std::vector<int> ans;
std::vector<int> nus;
std::vector<int> perm(int n){
    ans.resize(n);
    nus.clear();

    int l=0,r=n-1;
    int lv=query(l+1,r),rv=query(l,r-1);
    int now=n;
    
    while(l<r){
        if(lv>=rv){
            if(lv==now){
                ans[l]=nus.back();
                nus.pop_back();
            }else{
                ans[l]=lv;
                for(int i=now-1;i>lv;i--) nus.push_back(i);
                now=lv;
            }
            ++l;
            if(l==r) break;
            lv=query(l+1,r);
        }else{
            if(rv==now){
                ans[r]=nus.back();
                nus.pop_back();
            }else{
                ans[r]=rv;
                for(int i=now-1;i>rv;i--) nus.push_back(i);
                now=rv;
            }
            --r;
            if(l==r) break;
            rv=query(l,r-1);
        }
    }
    ans[l]=0;
    return ans;
}
