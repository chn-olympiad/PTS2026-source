#include"perm.h"
#include<vector>
#include<iostream>
using namespace std;
const int maxn=30005;
void init(int c,int t){
    return;
}
int qz[maxn],hz[maxn],p[maxn];
vector<int> perm(int n){
    int zr=n;
    hz[1]=qz[n]=n;
    for(int i=2;i<=n;++i){
        hz[i]=query(i-1,n-1);
        if(hz[i]==0){
            zr=i-1;
            break;
        }
    }
    for(int i=zr;i<n;++i)qz[i]=query(0,i-1);
    int l=zr,r=zr;p[zr]=0;vector<int> vc;
    for(int i=1;i<n;++i){
        if(hz[l]>i&&qz[r]>i){
            p[vc.back()]=i;
            vc.pop_back();
            continue;
        }
        if(hz[l]==i){
            while(1){
                l--;
                if(hz[l]>i)break;
                vc.push_back(l);
            }
            p[l]=i;
        }
        else if(qz[r]==i){
            while(1){
                r++;
                if(qz[r]>i)break;
                vc.push_back(r);
            }
            p[r]=i;
        }
    }
    vector<int> res;
    for(int i=1;i<=n;++i)res.push_back(p[i]);
    return res;
}