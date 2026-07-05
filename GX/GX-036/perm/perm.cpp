#include "perm.h"

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    std::vector<int>ans;
    bool vis[30005];
    int cnt=0;
    int l[30005],r[30005];
    int can[30005];
    for(int i=0;i<=n;i++){
        vis[i]=false;
        l[i]=0;
        r[i]=0;
        can[i]=-1;
    }
    for(int i=0;i<=n-1;i++){
        l[i]=query(0,i);
    }
    for(int i=n-1;i>=0;i--){
        r[i]=query(i,n-1);
    }
    for(int i=n-2;i>=0;i--){
        if(l[i]!=l[i+1]){
            can[i+1]=l[i];
            vis[l[i]]=true;
        }
    }
    for(int i=0;i<=n-1;i++){
        if(r[i]!=r[i-1]){
            can[i-1]=r[i];
            vis[r[i]]=true;
        }
    }
    for(int i=0;i<=n-1;i++){
        if(can[i]!=-1){
            ans.push_back(can[i]);
        }
        else{
            while(vis[cnt]==true){
                cnt++;
            }
            ans.push_back(cnt);
            vis[cnt]=true;
        }
    }
    return ans;
}
