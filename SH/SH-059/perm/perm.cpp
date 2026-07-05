#include "perm.h"
#include<iostream>
#include<algorithm>
#include<set>
std::vector<int> res;
constexpr int N = 4e4+7;
int now_c;
void init(int c, int t) {
    now_c=c;
    return;
}
int pos[N];
std::set<int> pts;
std::vector<int> perm(int n) {  
    std::vector<int>().swap(res);
    res.resize(n,-1);
    if(now_c>=11&&now_c<=12){
        for(int i=n-1;i>=1;--i){
            res[i]=query(0,i-1);
            if(res[i]==0)break;
        }
        for(int i=0;i<n-1;++i){
            if(res[i]==0)break;
            res[i]=query(i+1,n-1);
            if(res[i]==0)break;
        }
        return res;
    }
    for(int i=0;i<n;++i)pos[i]=-1;
    pts.clear();
    for(int i=0;i<n;++i)pts.insert(i);
    for(int i=n-1;i>=1;--i){
        int t=query(0,i-1);
        if(pos[t]==-1){
            pos[t]=i;
            res[i]=t;
            pts.erase(pts.find(i));
        }
        if(res[i]==0)break;
    }
    for(int i=0;i<n-1;++i){
        if(pos[0]!=-1&&i>=pos[0])break;
        int t = query(i+1,n-1);
        if(pos[t]==-1){
            pos[t]=i;
            res[i]=t;
            pts.erase(pts.find(i));
        }
    }
    int bst_l = n+1,bst_r = -1;
    for(int i=0;i<n;++i){
        // std::cout<<i<<" "<<"Shinnku"<<std::endl;
        if(pos[i]==-1){
            auto it = pts.lower_bound(bst_l);
            pos[i]=*it;
            pts.erase(it);
            res[pos[i]]=i;
        }
        bst_l = std::min(bst_l,pos[i]);
        bst_r = std::max(bst_r,pos[i]);
    }
    // for(const auto&v : res)std::cout<<v<<" ";
    // std::cout<<std::endl;
    return res;
}
