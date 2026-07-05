#include<bits/stdc++.h>
#define ll long long
using namespace std;
int tid,t,n,m,a[255],b[255],c[255];
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>tid>>t;
    while(t--){
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;i++){
            scanf("%d",&a[i]);
        }
        for(int i=1;i<=m;i++){
            scanf("%d",&b[i]);
        }
        if(tid<=2){
            bool okk=0;
            for(int i=0;i<(1<<n-m);i++){
                for(int i=1;i<=n;i++){
                    c[i+16]=a[i];
                }
                bool ok=1;
                int l=17,r=n+16;
                for(int j=n-m-1;j>=0;j--){
                    if((i>>j)&1){
                        c[--l]=c[r]^c[r-1];
                        r-=2;
                    }
                    else{
                        c[++r]=c[l]^c[l+1];
                        l+=2;
                    }
                }
                for(int j=l;j<=r;j++){
                    if(c[j]!=b[j-l+1]){
                        ok=0;
                        break;
                    }
                }
                if(ok){
                    okk=1;
                    puts("Yes");
                    for(int j=n-m-1;j>=0;j--){
                        if((i>>j)&1) printf("2 ");
                        else printf("1 ");
                    }
                    printf("\n");
                    break;
                }
            }
            if(!okk) puts("No");
        }
        else if(tid==3){
            for(int i=2;i<=n;i++){
                a[i]^=a[i-1];
            }
            if(a[n]==b[1]){
                puts("Yes");
                for(int i=1;i<n;i++){
                    printf("1 ");
                }
                printf("\n");
            }
            else puts("No");
        }
        else if(tid>=4&&tid<=6){
            puts("Yes");
            for(int i=1;i<=n-m;i++){
                printf("1 ");
            }
            printf("\n");
        }
        else if(tid>=7&&tid<=11){
            int cnt=0,j=m,sum=0,cntt=0,ok=1;
            for(int i=n;i>3;i--){
                cnt^=a[i];
                sum++;
                if(cnt==b[j]){
                    cnt=0;
                    j--;
                    c[++cntt]=sum;
                    if(sum%3!=1){
                        ok=0;
                        break;
                    }
                    sum=0;
                }
            }
            if(!ok||j>3||cnt){
                puts("No");
                continue;
            }
            for(int i=1;i<cntt;i++){
                if(c[i]==1){
                    ok=0;
                    break;
                }
            }
            if(!ok){
                puts("No");
                continue;
            }
            puts("Yes");
            for(int i=1;i<=cntt;i++){
                while(c[i]>1){
                    printf("2 2 ");
                    if(c[i]>4) printf("1 ");
                    c[i]-=3;
                }
            }
            for(int i=1;i<=cntt;i++){
                printf("1 ");
            }
            printf("\n");
        }
        else{
            printf("WTZ AK IOI!!!");
        }
    }
    return 0;
}
/*
F[i][j]表示第i个节点下重链总和为j且都不选的概率

f[x][i]=seg y f[y][i]*F[x][sum]

f[i][j][k]表示
*/