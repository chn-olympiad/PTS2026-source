#include"bits/stdc++.h"
#include"perm.h"
using namespace std;
void init(int c,int t){
    return;
}
std::vector<int> perm(int n){
    std::vector<int> a;
    a.resize(n);
    if(n<=100){
        int q[105][105],vis[105]={},visf[105]={};
        memset(q,0,sizeof q);
        for(int i=0;i<n;i++){
            for(int j=i;j<n;j++){
                int tmp=query(i,j);
                for(int k=i;k<=j;k++){
                    q[tmp][k]=1;
                }
            }
        }
        for(int k=0;k<n;k++){
            int flag=0;
            for(int i=0;i<n;i++){
                if(vis[i]){
                    continue;
                }
                int cnt=0,pos=n;
                for(int j=0;j<n;j++){
                    if(q[i][j]==0){
                        cnt++;
                        pos=j;
                    }
                }
                if(cnt==1){
                    flag=1;
                    a[pos]=i;
                    visf[pos]=1;
                    vis[i]=1;
                    for(int l=0;l<n;l++){
                        q[l][pos]=1;
                    }
                }
            }
            if(flag==0){
                break;
            }
        }
        int cntb=0,b[105]={};
        for(int i=0;i<n;i++){
            if(!vis[i]){
                b[++cntb]=i;
            }
        }
        for(int i=0;i<n;i++){
            if(visf[i]==0){
                a[i]=b[cntb];
                cntb--;
            }
        }
        return a;
    }
    else{
        std::vector<int> vis;
        vis.resize(n);
        int pos=0;
        for(int i=n-1;i>0;i--){
            int tmp=query(0,i-1);
            if(vis[tmp]){
                pos=i;
                break;
            }
            a[i]=tmp;
            vis[tmp]=1;
        }
        for(int i=0;i<pos;i++){
            int tmp=query(i+1,n-1);
            a[i]=tmp;
            vis[tmp]=1;
        }
        for(int i=0;i<n;i++){
            if(vis[i]==0){
                a[pos]=i;
            }
        }
    }
    return a;
}
