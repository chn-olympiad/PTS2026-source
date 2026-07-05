#include "perm.h"
#include<bits/stdc++.h>
int C,a[30005],q[105][105],k,pos=0;
bool u[30005],f[30005],flag;
std::vector<int> ans;

void init(int c, int t) {
    C=c;
    return;
}

void dfs(int dep){
    if (flag==1) return;
    if (dep>k){
        flag=1;
        for (int i=1;i<=k;i++){
            for (int j=i;j<=k;j++){
                memset(f,0,sizeof(f));
                for (int l=i;l<=j;l++) f[a[l]]=1;
                int mst=0;
                for (int l=0;l<=k;l++){
                    if (f[l]==0){
                        mst=l;
                        break;
                    }
                }
                if (mst!=q[i][j]){
                    flag=0;
                    break;
                }
            }
            if (flag==0) break;
        }
        std::cout<<flag<<std::endl;
        if (flag==1){
            ans.clear();
            for (int i=1;i<=k;i++)
                ans.push_back(a[i]);
        }
        return;
    }
    if (dep==pos){
        a[dep]=0;
        dfs(dep+1);
    }
    for (int i=1;i<k;i++){
        if (u[i]) continue;
        u[i]=1;
        a[dep]=i;
        dfs(dep+1);
        u[i]=0;
    }
}

std::vector<int> perm(int n) {
    for (int i=1;i<=n;i++)
        ans.push_back(0);
    if (C==9||C==10){
        memset(u,0,sizeof(u));
        a[0]=1;
        u[0]=1;
        for (int i=1;i<n;i++){
            a[i]=query(0,i);
            if (a[i]>a[i-1]){
                ans[i]=a[i-1];
                u[a[i-1]]=1;
            }
        }
        int t=0;
        for (int i=1;i<n;i++){
            if (ans[i]!=0) continue;
            while(u[t]==1) t++;
            u[t]=1;
            ans[i]=t;
        }
        return ans;
    }
    if (C==11||C==12){
        int l=0,r=n-1;
        while(l<r){
            int mid=(l+r)>>1;
            if (query(l,mid)!=0) r=mid;
            else l=mid+1;
        }
        ans[l]=0;
        int last=1;
        for (int i=1;i<n;i++){
            if (r<n-1&&query(l,r+1)>last){
                ans[r+1]=last;
                last++;
                r++;
            }
            else {
                ans[l-1]=last;
                last++;
                l--;
            }
        }
        return ans;
    }
    for (int i=1;i<=n;i++){
        for (int j=i;j<=n;j++){
            q[i][j]=query(i-1,j-1);
            if (i==j&&q[i][j]==1) pos=i; 
        }
    }
    k=n;
    flag=0;
    dfs(1);
    return ans;
}
