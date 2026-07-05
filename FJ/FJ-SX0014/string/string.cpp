#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll N=5005,inf=1e6;
int cid,T,n,k;
char s[N]; int a[N],c[N],ans;
void work1(){
    for(int i=1;i<=n;i++) a[i]=s[i]-'0';
    for(int L=n,K,cnt,flag1,flag2;L<=15;L++){
        K=(1<<L);
        for(int b=0;b<K;b++){
            for(int i=0;i<L;i++) c[i+1]=((b>>i)&1);
            cnt=flag1=0;
            for(int l=1;l+n-1<=L;l++)
                for(int d=1;d<=n;d++){
                    if(c[l+d-1]!=a[d]) break;
                    if(d==n) flag1=1;}
            if(!flag1) continue;
            for(int l=1;l<=L;l++)
                for(int d=1;(d<=n)&&(l+d-1<=L);d++)
                    if(c[l+d-1]==a[d]){
                        if(d==n);
                        else cnt++;}
                    else{
                        if(c[l+d-1]>a[d]);
                        else cnt+=(L-(l+d-1)+1);
                        break;}
            if(cnt==k){
                for(int i=1;i<=L;i++) printf("%d",c[i]); printf("\n");
                return ;}}}
    printf("Impossible\n");
}

int cst[N],dp0[2][N],las0[2][N],las1[2][N];
void work2(){       //  全零
    for(int i=1;i<=2000;i++) cst[i]=cst[i-1]+min(n-1,i);
    for(int b=0;b<=1;b++) for(int i=0;i<=2000;i++) dp0[b][i]=inf; dp0[0][0]=0;
    for(int b=0;b<=1;b++)
        for(int i=0;i<=2000;i++)
            for(int j=1;(j<=2000)&&(i+cst[j]<=2000);j++)
                if(dp0[b||(j>=n)][i+cst[j]]>dp0[b][i]+j+1){
                    dp0[b||(j>=n)][i+cst[j]]=dp0[b][i]+j+1;
                    las1[b||(j>=n)][i+cst[j]]=b;
                    las0[b||(j>=n)][i+cst[j]]=j;}
    if(dp0[1][k]>=inf){printf("Impossible\n");return ;}
    for(int e=1,u=0,v1,v2;k;){
        if(!u) u=1; else printf("1");
        for(int i=1;i<=las0[e][k];i++) printf("0");
        v1=las1[e][k],v2=k-cst[las0[e][k]]; e=v1,k=v2;}
    printf("\n");}

bool f3[2][2][105][N];
int c3[2][2][105][N],k3[2][2][105][N],v3[2][2][105][N];
void work3(){
    memset(f3,0,sizeof(f3));
    f3[0][0][0][0]=f3[1][0][0][0]=1;
    for(int vis=0;vis<=1;vis++)
        for(int b=0;b<=100;b++)
            for(int i=0;i<=k;i++){
                if(f3[0][vis][b][i]){
                    for(int j=1,nxt=i;b+j<=100;j++){ //  f0 insert 1
                        if(j>=n) nxt+=(n-1); else nxt+=(b+j); if(nxt>k) break;
                        f3[1][vis||(j>=n)][b+j][nxt]=1;
                        c3[1][vis||(j>=n)][b+j][nxt]=j;
                        k3[1][vis||(j>=n)][b+j][nxt]=i;
                        v3[1][vis||(j>=n)][b+j][nxt]=vis;}
                }
                if(f3[1][vis][b][i]){
                    for(int j=1,nxt=i;b+j<=100;j++){ //  f1 insert 0
                        nxt+=(b+j); if(nxt>k) break;
                        f3[0][vis][b+j][nxt]=1;
                        c3[0][vis][b+j][nxt]=j;
                        k3[0][vis][b+j][nxt]=i;
                        v3[0][vis][b+j][nxt]=vis;}
                }
            }
    ans=inf;
    for(int v=0;v<=1;v++)
        for(int b=0;b<=100;b++)
            if(f3[v][1][b][k]) ans=min(ans,b);
    if(ans>=inf){printf("Impossible\n");return ;}
    for(int v=0;v<=1;v++)
        for(int b=0;b<=100;b++)
            if(f3[v][1][b][k]) if(ans==b){
                for(int n1=v,n2=1,n3=b,n4=k,m1,m2,m3,m4;n3;){
                    for(int i=1;i<=c3[n1][n2][n3][n4];i++) printf("%d",n1);
                    m1=(n1^1),m2=v3[n1][n2][n3][n4],m3=n3-c3[n1][n2][n3][n4],m4=k3[n1][n2][n3][n4];
                    n1=m1,n2=m2,n3=m3,n4=m4;}
                printf("\n");
                return ;}
}

int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);

    // freopen("string3.in","r",stdin);
    // freopen("string3.out","w",stdout);

    scanf("%d%d",&cid,&T);
    while(T--){
        //      n~200 k~3000
        scanf("%d%d%s",&n,&k,s+1);

        if(cid<=3){work1();continue;}     //  15pts
        if(cid<=6){work2();continue;}     //  15pts
        if(cid<=9){work3();continue;}     //  15pts
    }
    return 0;}



/*


cd string
g++ string.cpp -o string.exe -std=c++14 -O2
g++ checker.cpp -o checker.exe -std=c++14 -O2
./string.exe
./checker.exe

diff string.out string.ans -w


*/

