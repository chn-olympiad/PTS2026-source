#include<bits/stdc++.h>
using namespace std;
const int M=255;
int n,m,a[M],b[M];
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,t;
    scanf("%d%d",&c,&t);
    while(t--){
        scanf("%d%d",&n,&m);
        for(int i=0;i<n;i++){
            scanf("%d",&a[i]);
        }
        for(int i=0;i<m;i++){
            scanf("%d",&b[i]);
        }
        if(m==n){
            int f=0;
            for(int i=0;i<n;i++){
                if(a[i]!=b[i]) f=1;
            }
            if(f==0) printf("Yes\n\n");
            else printf("No\n");
            continue;
        }
        printf("Yes\n");
        for(int i=0;i<n-m;i++){
            printf("1 ");
        }
        printf("\n");
    }
    return 0;
}
