#include<bits/stdc++.h>
using namespace std;

const int maxn=255;
int C,t,n,m,a[maxn],b[maxn],c[maxn];

int ch[maxn];
bool ok=0;
void dfs(int k,int l,int r){
    if(r-l+1==m){
        for(int i=l;i<=r;i++){
            if(c[i]!=b[i-l+1]) return;
        }
        ok=1;
        return;
    }
    int x=c[l],y=c[l+1];
    c[r+1]=x^y,c[l]=0,c[l+1]=0;
    ch[k]=1,dfs(k+1,l+2,r+1);
    c[r+1]=0,c[l]=x,c[l+1]=y;
    if(ok==1) return;

    x=c[r],y=c[r-1];
    c[l-1]=x^y,c[r]=0,c[r-1]=0;
    ch[k]=2,dfs(k+1,l-1,r-2);
    c[l-1]=0,c[r]=x,c[r-1]=y;
    if(ok==1) return;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%d%d",&C,&t);
    while(t--){
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;i++) scanf("%d",&a[i]);
        for(int i=1;i<=m;i++) scanf("%d",&b[i]);

        if(C<=2){
            ok=0;
            for(int i=1;i<=n;i++) c[i]=a[i];
            dfs(1,1,n);
            if(ok==1){
                printf("Yes\n");
                for(int i=1;i<=n-m;i++) printf("%d ",ch[i]);
                printf("\n");
            }
            else printf("No\n");
        }
        else if(C==3){
            int x=0;
            for(int i=1;i<=n;i++) x^=a[i];
            if(x==b[1]){
                printf("Yes\n");
                for(int i=1;i<=n-m;i++) printf("%d ",1);printf("\n");
            }
            else printf("No\n");
        }
        else{
            int x=0,y=0;
            for(int i=1;i<=n;i++) x^=a[i];
            for(int i=1;i<=m;i++) y^=b[i];
            if(x==y){
                printf("Yes\n");
                for(int i=1;i<=n-m;i++) printf("%d ",1);printf("\n");
            }
            else printf("No\n");
        }
    }
    return 0;
}
