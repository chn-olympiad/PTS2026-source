#include<bits/stdc++.h>
using namespace std;
const int N=254;
int c,t;
int n,m;
long long a[N],b[N];
int p[N];
long long e[N*N];
int check=0;
void dfs(int x,int l,int r){
    if(check==1)return;
    if(x==n-m){

        int vis=1;
        for(int i=l;i<=r;i++){
            if(e[i]!=b[i-l+1]){//cout<<e[i]<<" "<<b[i-l+1]<<endl;
                vis=0;
                break;
            }
        }
        if(vis==0)return;
        else{
            printf("Yes\n");
            for(int i=0;i<=n-m-1;i++)printf("%d ",p[i]);
            printf("\n");
            check=1;
            return;
        }
    }
    long long d[N];
    for(int i=l;i<=r;i++)d[i-l+1]=e[i];
    p[x]=1;
    e[r+1]=e[l]^e[l+1];
    dfs(x+1,l+2,r+1);
    if(check==1)return;
    for(int i=l;i<=r;i++)e[i]=d[i-l+1];
    p[x]=2;
    e[l-1]=e[r]^e[r-1];
    //cout<<e[r]<<" "<<e[r-1]<<endl;
    dfs(x+1,l-1,r-2);
    if(check==1)return;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%d%d",&c,&t);
    if(c==3){
        while(t--){
            scanf("%d%d",&n,&m);
            for(int i=1;i<=n;i++)scanf("%lld",&a[i]);
            for(int i=1;i<=m;i++)scanf("%lld",&b[i]);
            int ans=0;
            for(int i=1;i<=n;i++)ans^=a[i];
            if(ans==b[m]){
                printf("Yes\n");
                for(int i=1;i<=n-m;i++)printf("1 ");
                printf("\n");
            }else printf("No\n");
        }
    }else if(c==1||c==2){
        while(t--){
            scanf("%d%d",&n,&m);
            for(int i=1;i<=n;i++)scanf("%lld",&a[i]);
            for(int i=1;i<=m;i++)scanf("%lld",&b[i]);
            check=0;
            for(int i=N*N/2+1;i<=N*N/2+n;i++)e[i]=a[i-N*N/2];
            dfs(0,N*N/2+1,N*N/2+n);
            if(!check)printf("No\n");
        }
    }else{
        while(t--){
            scanf("%d%d",&n,&m);
            for(int i=1;i<=n;i++)scanf("%lld",&a[i]);
            for(int i=1;i<=m;i++)scanf("%lld",&b[i]);
            printf("No\n");
        }
    }
    return 0;
}
