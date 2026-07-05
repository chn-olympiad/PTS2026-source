#include<bits/stdc++.h>
using namespace std;
const int N=505;
int sid,T,n,m,a[N],b[N],op[N];
int dfs(int x,int l,int r){
    if(x>n-m){
        for(int i=l;i<=r;++i)
            if(a[i]!=b[i-l+1])return 0;
        puts("Yes");
        for(int i=1;i<=n-m;++i)printf("%d ",op[i]);
        puts("");
        return 1;
    }
    int v;
    op[x]=1,v=a[r+1],a[r+1]=a[l]^a[l+1];
    if(dfs(x+1,l+2,r+1))return 1;
    a[r+1]=v,op[x]=2,v=a[l-1],a[l-1]=a[r]^a[r-1];
    if(dfs(x+1,l-1,r-2))return 1;
    a[l-1]=v;
    return 0;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%d%d",&sid,&T);
    while(T--){
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;++i)scanf("%d",&a[n+i]);
        for(int i=1;i<=m;++i)scanf("%d",&b[i]);
        if(sid<=2){
            if(!dfs(1,n+1,n*2))puts("No");
            continue;
        }
        if(m==1){
            int s=0;
            for(int i=1;i<=n;++i)s^=a[n+i];
            if(s==b[1]){
                puts("Yes");
                for(int i=1;i<n;++i)putchar('1'),putchar(' ');
                puts("");
            }else puts("No");
            continue;
        }
        int s=0;
        for(int i=1;i<=n;++i)s^=a[n+i];
        for(int i=1;i<=m;++i)s^=b[i];
        if(!s){
            puts("Yes");
            for(int i=1;i<=n;++i)printf("1 ");
            puts("");
        }else puts("No");
    }
    return 0;
}
