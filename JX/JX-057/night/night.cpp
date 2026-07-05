#include <bits/stdc++.h>
#define debug(val) cerr<<"DEBUG: "#val" = "<<(val)<<"\n"
using namespace std;
typedef long long ll;
const ll mod=998244353;
const int N=300;
int n,m;
int a[N],b[N],ax[N],res[N];
deque<int> q;
void solve12(){
    for (int i=0;i<(1<<(n-m));i++){
        q.clear();
        for (int j=0;j<n-m;j++){
            if ((i>>j)&1) res[j+1]=1;
            else res[j+1]=2;
        }
        for (int j=1;j<=n;j++) q.push_back(a[j]);
        for (int j=1;j<=n-m;j++){
            if (res[j]==1){
                int u=q.front(); q.pop_front();
                int v=q.front(); q.pop_front();
                q.push_back(u^v);
            }
            if (res[j]==2){
                int u=q.back(); q.pop_back();
                int v=q.back(); q.pop_back();
                q.push_front(u^v);
            }
        }
        bool flag=1;
        for (int j=1;j<=m;j++){
            if (b[j]==q.front()) q.pop_front();
            else {
                flag=0;
                break;
            }
        }
        if (flag){
            printf("Yes\n");
            for (int j=1;j<=n-m;j++) printf("%d ",res[j]);
            printf("\n");
            return;
        }
    }
    printf("No\n");
    return;
}
void solve3(){
    if (ax[n]==b[1]){
        printf("Yes\n");
        for (int i=1;i<n;i++) printf("1 ");
        printf("\n");
    }
    else printf("No\n");
    return;
}
void solve456(){
    for (int l=1;l<=n;l++){
        for (int r=l;r<=n;r++){
            int x=ax[r]^ax[l-1];
            int y=ax[n]^x;
            if ((x==b[1] and y==b[2]) or (x==b[2] and y==b[1])){
                q.clear();
                for (int k=1;k<=n;k++) q.push_back(a[k]);
                int i=l-1,j=n-r,tot=0;
                while (i>=2 or j>=2){
                    while (i>=2){
                        i-=2;
                        int u=q.front(); q.pop_front();
                        int v=q.front(); q.pop_front();
                        q.push_back(u^v);
                        j++;
                        res[++tot]=1;
                    }
                    while (j>=2){
                        j-=2;
                        int u=q.back(); q.pop_back();
                        int v=q.back(); q.pop_back();
                        q.push_front(u^v);
                        i++;
                        res[++tot]=2;
                    }
                }
                if (res[tot]==1) i=r-l+1,j=0;
                if (res[tot]==2) i=0,j=r-l+1;
                while (i>=2 or j>=2){
                    while (i>=2){
                        i-=2;
                        int u=q.front(); q.pop_front();
                        int v=q.front(); q.pop_front();
                        q.push_back(u^v);
                        j++;
                        res[++tot]=1;
                    }
                    while (j>=2){
                        j-=2;
                        int u=q.back(); q.pop_back();
                        int v=q.back(); q.pop_back();
                        q.push_front(u^v);
                        i++;
                        res[++tot]=2;
                    }
                }
                if (q.size()==2){
                    if (q.front()==b[1] and q.back()==b[2]){
                        printf("Yes\n");
                        for (int k=1;k<=tot;k++) printf("%d ",res[k]);
                        printf("\n");
                        return;
                    }
                }
            }
        }
    }
    printf("No\n");
    return;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,Tcs;
    scanf("%d%d",&c,&Tcs);
    while (Tcs--){
        scanf("%d%d",&n,&m);
        for (int i=1;i<=n;i++) scanf("%d",&a[i]);
        for (int j=1;j<=m;j++) scanf("%d",&b[j]);
        for (int i=1;i<=n;i++) ax[i]=ax[i-1]^a[i];
        if (c==1 or c==2) solve12();
        else if (c==3 or m==1) solve3();
        else if (c==4 or c==5 or c==6) solve456();
        else solve12();
    }
    return 0;
}
/*
1 1
3 2
3 4 2
6 3
*/
