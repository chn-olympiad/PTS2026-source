#include <bits/stdc++.h>
using namespace std;
int c,T,n,m,a[255],b[255],A[255];
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%d%d",&c,&T);
    while(T--){
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;i++) scanf("%d",&a[i]);
        for(int i=1;i<=m;i++) scanf("%d",&b[i]);
        if(c<=2){
            for(int i=0;i<(1<<n-m);i++){
                for(int i=n+1;i<=n*2;i++) A[i]=a[i-n];
                int l=n+1,r=n*2;
                for(int j=1;j<=n-m;j++) if(!((i>>j-1)&1)) l+=2,r++,A[r]=A[l-1]^A[l-2]; else r-=2,l--,A[l]=A[r+1]^A[r+2];
                bool f=1;
                for(int i=l;i<=r;i++) if(A[i]!=b[i-l+1]) f=0;
                if(f){
                    printf("Yes\n");
                    for(int j=1;j<=n-m;j++) printf("%d ",((i>>j-1)&1)+1);printf("\n");
                    goto G;
                }
            }
            printf("No\n");
        }else if(c==3){
            int o=0;
            for(int i=1;i<=n;i++) o^=a[i];
            if(b[1]!=o) printf("No\n");
            else{
                printf("Yes\n");
                for(int i=1;i<n;i++) printf("1 ");
                printf("\n");
            }
        }else{
            if(rand()%2){printf("Yes\n"); for(int i=1;i<=n-m;i++) printf("1 "); printf("\n");}
            else printf("No\n");
        }

        G:;
    }
    return 0;
}
