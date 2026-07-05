#include<cstdio>
using namespace std;
#define N 252
int C,T;
int n,m;
int a[N],b[N],f[N<<1],l[N];
bool dfs(int x,int y){
    if(x==m){
        for(int c=y;c<y+m;c++) if(f[c]!=b[c-y]) return 0;
        puts("Yes");
        for(int c=0;c<n-m;c++) printf("%d ",l[c]);
        puts("");
        return 1;
    }
    l[n-x]=1;
    int tmp1=f[y],tmp2=f[y+1];
    f[y+x]=tmp1^tmp2;
    if(dfs(x-1,y+2)) return 1;
    f[y]=tmp1,f[y+1]=tmp2;
    tmp1=f[y+x-2],tmp2=f[y+x-1];
    f[y-1]=tmp1^tmp2;
    l[n-x]=2;
    if(dfs(x-1,y-1)) return 1;
    f[y+x-2]=tmp1,f[y+x-1]=tmp2;
    return 0;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%d%d",&C,&T);
    while(T--){
        scanf("%d%d",&n,&m);
        for(int c=0;c<n;c++) scanf("%d",a+c);
        for(int c=0;c<m;c++) scanf("%d",b+c);
        if(m==1){
            int sum=0;
            for(int c=0;c<n;c++){
                sum^=a[c];
            }
            if(sum==b[0]){
                puts("Yes");
                for(int c=1;c<n;c++) printf("1 ");
                puts("");
            }
            else puts("No");
        }
        else{
            for(int c=0;c<n;c++) f[c+N]=a[c];
            if(!dfs(n,N)) puts("No");
        }
    }
    return 0;
}
/*
10:46 12分暴力打完。
*/