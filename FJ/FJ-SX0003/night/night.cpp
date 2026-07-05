#include<bits/stdc++.h>
const int N=250;
int n,m,a[N+5],b[N+5],tid;
int f[N+5][N+5][N+5],co[N+5][N+5][N+5];
int g[N+5][N+5],qz[N+5];
int na[N+5];
void clean(){



}
int fans;
struct node{
    int l,r;
}hf[N+5];
int pr[N+5][N+5];
int ans[N+5],tot;
void subwork(int o,int xd){
    //if(xd==1&&o==0){
    //    printf("%d\n",xd);
    //}
    if(xd==1)xd=n+1;
    for(int d=0;d<=n/m+1;++d){
        for(int i=1;i<=n+1;++i)for(int j=0;j<=m;++j)g[i][j]=0;
        g[1][0]=1;
        for(int i=1;i<=n;++i){
            for(int j=0;j<m;++j)if(g[i][j]){
                for(int k=i+1;k<=n+1;++k)if((qz[k-1]^qz[i-1])==b[j+1]){
                    int flag=1;
                    if(i<=xd&&xd<k){
        //if(tid==31&&o==0&&xd==2&&d==0)printf("%d %d %d %d\n",i,j,k,f[k-i][xd-i][d]);
                        if(f[k-i][xd-i][d])flag=1;
                        else flag=0;
                    }
                    else if(i>xd){
                        if(f[k-i][0][d])flag=1;
                        else flag=0;
                    }
                    else{
                        if(d==0){
                            if(k-i==1)flag=1;
                            else flag=0;
                        }
                        else{
                            if(f[k-i][0][d-1])flag=1;
                            else flag=0;
                        }
                    }
                    g[k][j+1]=flag;
                    if(flag)pr[k][j+1]=i;
                }
            }
        }
        if(g[n+1][m]==1){
            printf("Yes\n");
            for(int i=1;i<=n-m;++i)printf("1 ");
            printf("\n");
            //int bl=0;
            //for(int i=n+1,j=m;j;--j){
            //    hf[j]={pr[i][j],i-1};
            //    if(pr[i][j]<=xd&&xd<=i-1)
            //    i=pr[i][j];
            //}
            //tot=0;
            //for(int i=xd,bl=)
            fans=1;
            return;
        }
    }
}
void taskwork(int o){
    for(int i=1;i<=n;++i){
        if(fans)return;
        int xd=0;
        for(int j=1,k=i;j<=n;++j){
            na[j]=a[k];
            if(k==1)xd=j;
            k==n?k=1:++k;
        }
        qz[0]=0;
        for(int j=1;j<=n;++j)qz[j]=qz[j-1]^na[j];
        subwork(o,xd);
    }
}
void work(){
    fans=0;
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;++i)scanf("%d",&a[i]);
    for(int i=1;i<=m;++i)scanf("%d",&b[i]);
    //if(tid==31){
    //    printf("%d %d\n",n,m);
    //    for(int i=1;i<=n;++i)printf("%d ",a[i]);
    //    printf("\n");
    //    for(int i=1;i<=m;++i)printf("%d ",b[i]);
    //    printf("\n");
    //}
    if(m==1){
        int s=0;
        for(int i=1;i<=n;++i)s^=a[i];
        if(s!=b[1]){
            printf("No\n");
            return;
        }
        printf("Yes\n");
        for(int i=1;i<n;++i)printf("1 ");
        printf("\n");
        return;
    }
    if(n==m){
        int flag=0;
        for(int i=1;i<=n;++i)if(a[i]!=b[i]){
            flag=1;
            break;
        }
        if(flag)printf("No\n");
        else printf("Yes\n\n");
        return;
    }
    taskwork(0);
    if(!fans){
        std::reverse(a+1,a+n+1);
        std::reverse(b+1,b+m+1);
        taskwork(1);
    }
    if(!fans){
        printf("No\n");
    }
}
int cid,Tcase;
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    //f[1][0][0]=1;
    f[1][1][0]=1;
    for(int i=2;i<=N;++i){
        for(int j=0;j<=i;++j){
            for(int k=0;k<=N;++k){
                if(j>=2&&f[i-1][j-2][k])f[i][j][k]=1,co[i][j][k]=2;
                if(j+2<=i&&f[i-1][j+1][k])f[i][j][k]=1,co[i][j][k]=1;
                if(j==i&&k&&f[i][0][k-1])f[i][j][k],co[i][j][k]=0;
            }
        }
    }
    //for(int k=0;k<=N;++k){
    //    for(int i=1;i<=N;++i){
    //        printf("%d",f[i][0][k]);
    //    }
    //    printf("\n");
    //}
    //fflush(stdout);
    scanf("%d%d",&cid,&Tcase);
    for(tid=1;tid<=Tcase;++tid){
        clean();
        work();
    }
    return 0;
}