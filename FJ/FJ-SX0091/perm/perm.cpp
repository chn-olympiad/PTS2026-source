#include "perm.h"
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    std::vector<int> a(n);
    long long vis[30005],vis1[30005];
    for(int i=0;i<n;i++){
        vis[i]=0,vis1[i]=0;
    }
    for(int i=0;i<n/2;i++){
        int k=query(0,n-i-2),k1=query(i+1,n-1);
        if(vis[k]!=1){
            vis[k]=1;
            vis1[n-i-1]=1;
            a[n-i-1]=k;
        }
        if(vis[k1]!=1){
            vis[k1]=1;
            vis1[i]=1;
            a[i]=k1;
        }
    }
    for(int i=0;i<n;i++){
        if(vis1[n-i-1]!=0){
            continue;
        }
        int k=query(0,n-i-2);
        for(int j=k;j<n;j++){
            if(vis[j]!=1){
                vis[j]=1;
                a[n-i-1]=j;
                break;
            }
        }
    }
    return a;
}
