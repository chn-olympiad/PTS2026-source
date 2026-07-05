#include "perm.h"
void init(int c,int t){
    return;
}
std::vector<int>perm(int n){
    std::vector<int>v(n,-1);
    std::vector<bool>vis(n);
    int L=0,R=n-1,pos=-1;
    while(L<=R){
        int mid=(L+R)>>1;
        if(query(0,mid)){
            pos=mid;
            R=mid-1;
        }
        else L=mid+1;
    }
    v[pos]=0;
    vis[0]=true;
    L=R=pos;
    for(int i=1;i<n;i++){
        int l=0,r=R;
        pos=-1;
        while(l<=r){
            int mid=(l+r)>>1;
            int x=query(mid,R);
            if(x<=i){
                r=mid-1;
            }
            else{
                pos=mid;
                l=mid+1;
            }
        }
        if(pos!=-1){
            v[pos]=i,L=pos;
            vis[i]=true;
            int P=query(L,R);
            for(int j=L;j<=R;j++){
                if(v[j]==-1&&i+1<P){
                    v[j]=++i;
                    vis[i]=true;
                }
            }
            continue;
        }
        l=L,r=n-1;
        while(l<=r){
            int mid=(l+r)>>1;
            int x=query(L,mid);
            if(x<=i){
                l=mid+1;
            }
            else{
                pos=mid;
                r=mid-1;
            }
        }
        v[pos]=i,R=pos;
        vis[i]=true;
        int P=query(L,R);
        for(int j=L;j<=R;j++){
            if(vis[j]==-1&&i+1<P){
                v[j]=++i;
                vis[i]=true;
            }
        }
    }
    for(int i=0,j=0;i<n&&j<n;i++){
        while(v[j]!=-1&&j+1<n)j++;
        if(!vis[i])v[j]=i;
    }
    return v;
}
