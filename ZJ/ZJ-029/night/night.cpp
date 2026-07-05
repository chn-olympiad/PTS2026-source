#include<bits/stdc++.h>
#define N 255
using namespace std;
int shifou[N][N][N][2];
int vis[N][N][N][2];
int heli(int n,int l,int r,int op){
    if(n==1)return 0;
    if(n==2){
        if(op==0){
            if(l==1&&r==1)return 1;
            else return 0;
        }
        else {
            if(l==2&&r==2)return 1;
            else return 0;
        }
    }
    if(vis[n][l][r][op])return shifou[n][l][r][op];
    vis[n][l][r][op]=1;
    shifou[n][l][r][op]=0;
    if(l>=3)shifou[n][l][r][op]|=heli(n-1,l-2,r-2,op);
    if(r+2<=n)shifou[n][l][r][op]|=heli(n-1,l+1,r+1,op);
    if(l==1&&l+1<=r){
        shifou[n][l][r][op]|=heli(n-1,r-1,n-2,op^1);
    }
    if(l+1<=r&&r==n){
        shifou[n][l][r][op]|=heli(2,l,n-2,op^1);
    }
    return shifou[n][l][r][op];
}
int duilie[N*10];
int n,m;
int a[N],b[N];
int pan(vector<int> caozuo){
    int he=N*4-125;
    for(int i=1;i<=n;i++){
        duilie[he+i-1]=a[i];
    }
    int ta=he+n-1;
    for(int op:caozuo){
        if(op==1){
            duilie[++ta]=duilie[he]^duilie[he+1];
            he+=2;
        }
        else {
            duilie[--he]=duilie[ta]^duilie[ta-1];
            ta-=2;
        }
    }
    for(int i=1;i<=m;i++){
        if(duilie[he+i-1]!=b[i])return 0;
    }
    return 1;
}
void shuchu1(int geshu1,int geshu2){
    while(geshu1--){
        printf("%d ",1);
    }
    while(geshu2--){
        printf("%d ",2);
    }
    puts("");
    return;
}
int Ceshidian;
void solve(){
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;i++)scanf("%d",&a[i]);
    for(int i=1;i<=m;i++)scanf("%d",&b[i]);
    int yihuo=0;
    for(int i=1;i<=n;i++)yihuo^=a[i];
    for(int i=1;i<=m;i++)yihuo^=b[i];
    if(yihuo!=0){
        puts("No");
        return;
    }
    if(Ceshidian<=2){
        int cishu=(n-m);
        for(int s=0;s<(1<<cishu);s++){
            vector<int>caozuo;
            for(int i=0;i<cishu;i++){
                if((s>>i)&1){
                    caozuo.push_back(1);
                }
                else caozuo.push_back(2);
            }
            if(pan(caozuo)){
                puts("Yes");
                for(int op:caozuo){
                    printf("%d ",op);
                }
                puts("");
                return;
            }
        }
        puts("No");
        return;
    }
    else if(Ceshidian==3){
        puts("Yes");
        for(int i=1;i<=n-m;i++){
            printf("%d ",1);
        }
        puts("");
    }
    else if(Ceshidian<=6){
        for(int i=1;i<=n;i++){
            int yihuo=0;
            for(int j=i;j<=n;j++){
                yihuo^=a[j];
                if(i==1&&j==n)continue;
                if(yihuo==b[1]){
                    if(heli(n,i,j,0)){
                        puts("Yes");
                        for(int i=1;i<=n-m;i++){
                            printf("%d ",1);
                        }
                        puts("");
                    }
                }
                if(yihuo==b[2]){
                    if(heli(n,i,j,1)){
                        puts("Yes");
                        for(int i=1;i<=n-m;i++){
                            printf("%d ",1);
                        }
                        puts("");
                    }
                }
            }
        }
        puts("No");
        return;
    }
    puts("No");
    return;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int t;scanf("%d%d",&Ceshidian,&t);
    while(t--){
        solve();
    }
    return 0;
}