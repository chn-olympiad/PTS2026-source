#include<bits/stdc++.h>
using namespace std;
int n,m,a[255],b[255],ans[255],t[1005],flag=0;
void dfs(int dep){
    if (flag==1) return;
    if (dep>n-m){
        memset(t,0,sizeof(t));
        int l=291,r=291+n-1;
        for (int i=1;i<=n;i++)
            t[l+i-1]=a[i];
        for (int i=1;i<=n-m;i++){
            if (ans[i]==2){
                t[l-1]=t[r-1] xor t[r];
                l--;
                r-=2;
            }
            else {
                t[r+1]=t[l] xor t[l+1];
                l+=2;
                r++;
            }
        }
        bool f=1;
        for (int i=1;i<=m;i++){
            if (t[l+i-1]!=b[i]){
                f=0;
                break;
            }
        }
        if (f){
            flag=1;
            puts("Yes");
            for (int i=1;i<=n-m;i++)
                printf("%d ",ans[i]);
            printf("\n");
        }
        return;
    }
    ans[dep]=1;
    dfs(dep+1);
    ans[dep]=2;
    dfs(dep+1);
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,T;
    scanf("%d%d",&c,&T);
    while(T--){
        scanf("%d%d",&n,&m);
        for (int i=1;i<=n;i++)
            scanf("%d",&a[i]);
        for (int i=1;i<=m;i++)
            scanf("%d",&b[i]);
        if (n<m){
            puts("No");
            continue;
        }
        if (n==m){
            bool fl=1;
            for (int i=1;i<=n;i++){
                if (a[i]!=b[i]){
                    puts("No");
                    fl=0;
                    break;
                }
            }
            if (fl){
                puts("Yes");
                puts("");
                continue;
            }
        }
        flag=0;
        dfs(1);
        if (flag==0) puts("No");
    }
    return 0;
}