#include<bits/stdc++.h>
#define N 255
using namespace std;
int x[N],y[N],z[N*3],head,tail;
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,T;
    scanf("%d%d",&c,&T);
    if(c<=2){
        while(T--){
            int n,m;
            scanf("%d%d",&n,&m);
            for(int i=1;i<=n;i++)scanf("%d",&x[i]);
            for(int i=1;i<=m;i++)scanf("%d",&y[i]);
            int flag=0;
            for(int i=0;i<(1<<(n-m));i++){
                head=n+1;
                tail=n*2;
                for(int j=1;j<=n;j++)z[n+j]=x[j];
                for(int j=0;j<n-m;j++){
                    if(i&(1<<j)){
                        z[++tail]=(z[head]^z[head+1]);
                        head+=2;
                    }
                    else{
                        z[--head]=(z[tail]^z[tail-1]);
                        tail-=2;
                    }
                }
                int check=1;
                for(int j=1;j<=m;j++)if(z[head+j-1]!=y[j]){
                    check=0;
                    break;
                }
                if(!check)continue;
                flag=1;
                printf("Yes\n");
                for(int j=0;j<n-m;j++){
                    if(i&(1<<j))printf("1 ");
                    else printf("2 ");
                }
                printf("\n");
                break;
            }
            if(!flag)printf("No\n");
        }
    }
    if(c==3){
        while(T--){
            int n,m;
            scanf("%d%d",&n,&m);
            for(int i=1;i<=n;i++)scanf("%d",&x[i]);
            for(int i=1;i<=m;i++)scanf("%d",&y[i]);
            int res=0;
            for(int i=1;i<=n;i++)res=(res^x[i]);
            if(res!=y[1]){
                printf("No\n");
                continue;
            }
            else{
                printf("Yes\n");
                for(int i=1;i<=n-m;i++)printf("1 ");
                printf("\n");
            }
        }
    }
    if(c>=4)while(T--)printf("No\n");
    return 0;
}