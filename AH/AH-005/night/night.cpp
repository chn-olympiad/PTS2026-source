#include<bits/stdc++.h>
using namespace std;
namespace sub1{
    const int Maxn=25;
    int n,m,a[Maxn],b[Maxn],stk[Maxn],c[Maxn*3];
    bool findans=0;
    void dfs(int u,int l,int r){
        if (findans) return ;
        if (u>n-m){
            bool flg=1;
            for(int i=l;i<=r;++i) if (c[i]!=b[i-l+1]) flg=0;
            if (flg){
                printf("Yes\n");findans=1;
                for(int i=1;i<u;++i) printf("%d ",stk[i]);
                putchar(10);
            }
            return ;
        }
        int a=c[l],b=c[l+1];c[r+1]=a^b;
        stk[u]=1;dfs(u+1,l+2,r+1);c[l]=a;c[l+1]=b;
        a=c[r],b=c[r-1];c[l-1]=a^b;
        stk[u]=2;dfs(u+1,l-1,r-2);c[r]=a;c[r-1]=b;
    }
    void work(){
        scanf("%d%d",&n,&m);findans=0;
        for(int i=1;i<=n;++i){scanf("%d",a+i);c[i+n]=a[i];}
        for(int i=1;i<=m;++i) scanf("%d",b+i);
        dfs(1,n+1,n*2);if (!findans) printf("No\n");
    }
}
namespace sub2{
    int n,m;
    void work(){
        scanf("%d%d",&n,&m);int ans=0;
        for(int i=1,a;i<=n;++i){scanf("%d",&a);ans^=a;}
        int b;scanf("%d",&b);
        if (ans==b){
            printf("Yes\n");
            for(int i=1;i<=n-m;++i) printf("1 ");
            putchar(10);
        }
        else{
            printf("No\n");
        }
    }
}
namespace sub3{
    int f[2][255][255][255];
    int g[2][255][255];
    void init(){
        memset(f,-1,sizeof(f));
        memset(g,-1,sizeof(g));
    }
    bool dfs3(int flg,int a,int b,int c);
    bool dfs2(int flg,int a,int b);
    void solve3(int flg,int a,int b,int c);
    void solve2(int flg,int a,int b);
    bool dfs3(int flg,int a,int b,int c){
        if (f[flg][a][b][c]!=-1) return f[flg][a][b][c];
        int res=0;
        if (a==2) res|=dfs2(flg^1,b,c+1);
        else if (a>2) res|=dfs3(flg,a-2,b,c+1);
        if (c==2) res|=dfs2(flg,a+1,b);
        else if (c>2) res|=dfs3(flg,a+1,b,c-2);
        return f[flg][a][b][c]=res;
    }
    bool dfs2(int flg,int a,int b){
        if (flg==0&&a==1&&b==1) return 1;
        if (g[flg][a][b]!=-1) return g[flg][a][b];
        int res=0;
        if (a==2) res|=dfs2(flg^1,b,1);
        else if (a>2) res|=dfs3(flg,a-2,b,1);
        if (b==2) res|=dfs2(flg^1,1,a);
        else if (b>2) res|=dfs3(flg^1,1,a,b-2);
        return g[flg][a][b]=res;
    }
    void solve3(int flg,int a,int b,int c){
        if (a==2&&dfs2(flg^1,b,c+1)){printf("1 ");solve2(flg^1,b,c+1);return ;}
        else if (a>2&&dfs3(flg,a-2,b,c+1)){printf("1 ");solve3(flg,a-2,b,c+1);return ;}
        if (c==2&&dfs2(flg,a+1,b)){printf("2 ");solve2(flg,a+1,b);return ;}
        else if (c>2&&dfs3(flg,a+1,b,c-2)){printf("2 ");solve3(flg,a+1,b,c-2);return ;}
    }
    void solve2(int flg,int a,int b){
        if (flg==0&&a==1&&b==1) return ;
        if (a==2&&dfs2(flg^1,b,1)){printf("1 ");solve2(flg^1,b,1);return ;}
        else if (a>2&&dfs3(flg,a-2,b,1)){printf("1 ");solve3(flg,a-2,b,1);return ;}
        if (b==2&&dfs2(flg^1,1,a)){printf("2 ");solve2(flg^1,1,a);return ;}
        else if (b>2&&dfs3(flg^1,1,a,b-2)){printf("2 ");solve3(flg^1,1,a,b-2);return ;}
    }
    int a[255],b[255],n,m;
    int calc(int l,int r){return a[r]^a[l-1];}
    void work(){
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;++i){scanf("%d",a+i);a[i]^=a[i-1];}
        for(int i=1;i<=m;++i) scanf("%d",b+i);
        for(int l=1;l<n;++l){
            if (calc(1,l)==b[1]&&calc(l+1,n)==b[2]&&dfs2(0,l,n-l)){
                printf("Yes\n");
                solve2(0,l,n-l);putchar(10);
                return ;
            }
            if (calc(1,l)==b[2]&&calc(l+1,n)==b[1]&&dfs2(1,l,n-l)){
                printf("Yes\n");
                solve2(1,l,n-l);putchar(10);
                return ;
            }
        }
        for(int l=1;l<n;++l) for(int r=1;l+r<n;++r){
            if ((calc(1,l)^calc(l+r+1,n))==b[1]&&calc(l+1,l+r)==b[2]&&dfs3(0,l,r,n-l-r)){
                printf("Yes\n");
                solve3(0,l,r,n-l-r);putchar(10);
                return ;
            }
            if ((calc(1,l)^calc(l+r+1,n))==b[2]&&calc(l+1,l+r)==b[1]&&dfs3(1,l,r,n-l-r)){
                printf("Yes\n");
                solve3(1,l,r,n-l-r);putchar(10);
                return ;
            }
        }
        printf("No\n");
    }
}
namespace sub4{
    int a[255],b[255],n,m,stk[255],top;
    int calc(int l,int r){return a[r]^a[l-1];}
    void work(){
        scanf("%d%d",&n,&m);top=0;
        for(int i=1;i<=n;++i){scanf("%d",a+i);a[i]^=a[i-1];}
        for(int i=1;i<=m;++i) scanf("%d",b+i);
        int cnt=0;bool flg=0;
        for(int i=4,p=4;i<=n;++i){
            int j=i;
            for(;j<=n;++j) if (calc(i,j)==b[p]&&(j-i+1)%3==1){
                if (p==m&&j!=n) continue;
                if (flg&&j==i) continue;
                if (j!=i) flg=1;
                int c=(j-i+1)/3;++cnt;
                for(int i=1;i<=c;++i){
                    if (i>1) stk[++top]=1;
                    stk[++top]=2;stk[++top]=2;
                }
                i=j;++p;break;
            }
            if (j>n){printf("No\n");return ;}
        }
        printf("Yes\n");
        while(top) printf("%d ",stk[top--]);
        for(int i=1;i<=cnt;++i) printf("1 ");
        putchar(10);
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,t;scanf("%d%d",&c,&t);
    if (4<=c&&c<=6) sub3::init();
    while(t--){
        if (c<=2) sub1::work();
        else if (c<=3) sub2::work();
        else if (c<=6) sub3::work();
        else if (c<=11) sub4::work();
    }
    return 0;
}