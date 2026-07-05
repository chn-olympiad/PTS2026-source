#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll N=1005,inf=1e6;
int cid,T,n,m,a[N],b[N],sum1,sum2;

int head,tail,val[N],flag0,op[N],len;
void dfs0(int step){
    if(step==n-m){
        for(int i=0;i<m;i++) if(val[head+i]!=b[i+1]) return ;
        flag0=1; printf("Yes\n");
        for(int i=0;i<step;i++) printf("%d ",op[i]); printf("\n");
        return ;}
    int v0,v1;
    v0=val[head++]; v1=val[head++]; op[step]=1;
    val[++tail]=(v0^v1); dfs0(step+1); if(flag0) return ; tail--;
    val[--head]=v1; val[--head]=v0;
    v0=val[tail--]; v1=val[tail--]; op[step]=2;
    val[--head]=(v0^v1); dfs0(step+1); if(flag0) return ; head++;
    val[++tail]=v1; val[++tail]=v0;}
void work1(){
    head=1+16,tail=n+16,flag0=0;
    for(int i=1;i<=n;i++) val[i+16]=a[i];
    dfs0(0);
    if(!flag0) printf("No\n");}

bool dp[270][270]; int R[270][270];
int pre1[N],pre2[N],fir,cnt[N],l0;
void work2(){
    for(int i=1;i<=n;i++) pre1[i]=pre1[i-1]^a[i];
    for(int i=1;i<=m;i++) pre2[i]=pre2[i-1]^b[i];

    for(int i=1;i<=m-1;i++) if(a[i]==b[i]) fir=i; else break;
    for(int i=0;i<=n;i++) for(int j=0;j<=m;j++) dp[i][j]=0; dp[n][m]=1;
    for(int i=m,las;i>=1;i--){
        las=-1; for(int j=n;j>=1;j--) if(dp[j][i]){las=j;break;}
        if(las==-1) break;
        for(int j=las-4;j>=1;j-=3) if((pre1[j]^pre2[i-1])==0){dp[j][i-1]=1; R[j][i-1]=las;}}
    if(dp[fir][fir]){
        printf("Yes\n");

        l0=0; for(int i=fir+1,p=fir;i<=m;i++){
            cnt[++l0]=R[p][i-1]-p;
            p=R[p][i-1];}
        
        for(int i=l0,x,y,op;i>=1;i--){
            x=0,y=cnt[i],op=1;
            while((x!=2)||(y!=0)){
                if(op){
                    for(int j=1;j<=(y/2);j++) printf("2 ");
                    x+=(y/2),y&=1;}
                else{
                    for(int j=1;j<=(x/2);j++) printf("1 ");
                    y+=(x/2),x&=1;}
                op^=1;}}
        
        for(int i=fir+1;i<=m;i++) printf("1 ");
        printf("\n");
    }
    else printf("No\n");
}

bool ABA[260][260][260],BAB[260][260][260];
void pre3(){
    ABA[1][1][0]=BAB[0][1][1]=1;
    for(int len=2;len<=250;len++)
        for(int i=0;i<=len;i++)
            for(int j=0,p;i+j<=len;j++){
                p=len-i-j;
                if(ABA[i][j][p]){
                    if(i==0) BAB[j][p][0]=1;
                    else ABA[i-1][j][p+2]=1;
                    if(p==0) BAB[0][i][j]=1;
                    else ABA[i+2][j][p-1]=1;
                }
                if(BAB[i][j][p]){
                    if(i==0) ABA[j][p][0]=1;
                    else BAB[i-1][j][p+2]=1;
                    if(p==0) ABA[0][i][j]=1;
                    else BAB[i+2][j][p-1]=1;
                }
            }
}
void wri(int op,int x,int y,int z){
    if(x+y+z==2){return ;}
    if(op==0){      //  ABA
        if((x>=2)&&ABA[x-2][y][z+1]){
            printf("1 "); wri(0,x-2,y,z+1);
            return ;}
        if((z>=2)&&ABA[x+1][y][z-2]){
            printf("2 "); wri(0,x+1,y,z-2);
            return ;}
        if(x==0){wri(1,y,z,0);return ;}
        if(z==0){wri(1,0,x,y);return ;}}
    else{
        if((x>=2)&&BAB[x-2][y][z+1]){
            printf("1 "); wri(1,x-2,y,z+1);
            return ;}
        if((z>=2)&&BAB[x+1][y][z-2]){
            printf("2 "); wri(1,x+1,y,z-2);
            return ;}
        if(x==0){wri(0,y,z,0);return ;}
        if(z==0){wri(0,0,x,y);return ;}}
}
void work3(){
    if(m>=3){printf("No\n");return ;}
    for(int i=1;i<=n;i++) pre1[i]=pre1[i-1]^a[i];
    for(int i=1;i<=m;i++) pre2[i]=pre2[i-1]^b[i];
    
    for(int i=0;i<=n;i++)
        for(int j=0,p,w2;i+j<=n;j++){
            p=n-i-j;
            w2=(pre1[i]^pre1[i+j]);

            if(ABA[i][j][p])
                if(w2==b[2]){
                    printf("Yes\n");
                    wri(0,i,j,p); printf("\n");
                    return ;
                }
            if(BAB[i][j][p])
                if(w2==b[1]){
                    printf("Yes\n");
                    wri(1,i,j,p); printf("\n");
                    return ;
                }
        }

    printf("No\n");}

int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);

    // freopen("night4.in","r",stdin);
    // freopen("night4.out","w",stdout);

    scanf("%d%d",&cid,&T);
    if((4<=cid)&&(cid<=6)) pre3();
    while(T--){
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;i++) scanf("%d",&a[i]);
        for(int i=1;i<=m;i++) scanf("%d",&b[i]);
        sum1=sum2=0;
        for(int i=1;i<=n;i++) sum1^=a[i];
        for(int i=1;i<=m;i++) sum2^=b[i];
        if(sum1!=sum2){printf("No\n");continue;}
        if(m==1){
            printf("Yes\n");
            for(int i=1;i<=n-m;i++) printf("1 "); printf("\n");
            continue;}
        if(n==m){
            int flag0=1;
            for(int i=1;i<=n;i++) if(a[i]!=b[i]){flag0=0; printf("No\n"); break;}
            if(flag0) printf("Yes\n\n"); else printf("No\n");
            continue;}
        
        if((0<=cid)&&(cid<=2)){work1();continue;}
        if((4<=cid)&&(cid<=6)){work3();continue;}
        if((7<=cid)&&(cid<=11)){work2();continue;}
    }
    return 0;}



/*


cd night
g++ night.cpp -o night.exe -std=c++14 -O2
g++ checker.cpp -o checker.exe -std=gnu++14 -O2 -static
./night.exe
./checker.exe

7 2
3 4 1 5 6 0 5
3 3


*/

