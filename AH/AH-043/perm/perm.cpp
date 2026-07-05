#include <iostream>
#include <vector>
#include <cstdio>
#include <algorithm>
#include "perm.h"
using namespace std;
void init(int c, int t) {
    return ;
}
int pre_min[30010],suf_min[30010];
int tar_val[30010];
bool vis_num[30010];
vector<int> cnt_box[30010];
std::vector<int> perm(int n){
    for(int i=1;i<=n;i++){
        pre_min[i]=suf_min[i]=0;
        tar_val[i]=-1;
    }
    for(int i=0;i<n;i++){
        vis_num[i]=false;
    }
    for(int i=0;i<=n;i++){
        cnt_box[i].clear();
    }
    int pos=1;
    while(pos<n){
        pre_min[pos]=query(pos,n-1);
        if(pre_min[pos]==0){
            break;
        }
        pos++;
    }
    for(int i=pos+1;i<=n;i++){
        suf_min[i]=query(0,i-2);
    }
    pre_min[0]=n;
    suf_min[n+1]=n;
    for(int i=1;i<=n;i++){
        if(pre_min[i]!=pre_min[i-1]){
            tar_val[i]=pre_min[i];
        }
    }
    for(int i=n;i>=1;i--){
        if(suf_min[i]!=suf_min[i+1]){
            tar_val[i]=suf_min[i];
        }
    }
    for(int i=1;i<=n;i++){
        if(tar_val[i]!=-1){
            vis_num[tar_val[i]]=true;
        }
    }
    vector<int> vec;
    for(int i=n-1;i>=0;i--){
        if(vis_num[i]==false){
            vec.push_back(i);
        }
    }
    int pre_pos=0;
    for(int i=1;i<=n;i++){
        int lim_val=max(pre_min[i],suf_min[i]);
        if(tar_val[i]==-1){
            cnt_box[lim_val].push_back(i);
        }
    }
    for(int i=n-1;i>=0;i--){
        for(int j=0;j<cnt_box[i].size();j++){
            int id=cnt_box[i][j];
            tar_val[id]=vec[pre_pos++];
        }
    }
    vector<int> ans;
    for(int i=1;i<=n;i++){
        ans.push_back(tar_val[i]);
    }
    return ans;
    
}