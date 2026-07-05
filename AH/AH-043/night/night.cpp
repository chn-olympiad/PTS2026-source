#include<iostream>
#include<cstdio>
using namespace std;
int n,m,a[260],b[260],num[760];
int ans[260];
bool ok;
void dfs(int l,int r){
    if(ok){
        return ;
    }
    int cur=r-l+1;
    if(cur==m){
        bool flag=true;
        for(int i=1;i<=m;i++){
            if(b[i]!=num[l+i-1]){
                flag=false;
                break;
            }
        }
        if(flag){
            ok=true;
            printf("Yes\n");
            for(int i=n;i>m;i--){
                printf("%d ",ans[i]);
            }
            printf("\n");
        }
        return ;
    }
    int num0=num[l-1],num5=num[r+1];
    num[l-1]=num[r-1]^num[r];
    ans[cur]=2;
    dfs(l-1,r-2);
    num[l-1]=num0;
    num[r+1]=num[l]^num[l+1];
    ans[cur]=1;
    dfs(l+2,r+1);
    num[r+1]=num5;
}
void solve(){
    scanf("%d %d",&n,&m);
    for(int i=1;i<=n;i++){
        scanf("%d",&a[i]);
    }
    for(int i=1;i<=m;i++){
        scanf("%d",&b[i]);
    }
    if(m==1){
        int sum=0;
        for(int i=1;i<=n;i++){
            sum^=a[i];
        }
        if(sum==b[1]){
            printf("Yes\n");
            for(int i=1;i<n;i++){
                printf("1 ");
            }
            printf("\n");
        }
        else{
            printf("No\n");
        }
    }
    else{
        for(int i=1;i<=n;i++){
            num[n+i]=a[i];
        }
        ok=false;
        dfs(n+1,2*n);
        if(!ok){
            printf("No\n");
        }
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,T;
    scanf("%d %d",&c,&T);
    while(T--){
        solve();
    }
    return 0;
}