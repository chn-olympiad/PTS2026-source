#include<bits/stdc++.h>
using namespace std;
const int N=209;
int C,T,n,m,ans,fl,la,f[3009][3009];
char s[N],t[N],w[N];
void dfs1(int x,int sm,int ms){
    if(x>=ans+1||sm>m)return;
    if(sm==m&&ms){
        ans=x-1;fl=1;
        for(int i=1;i<=ans;i++)t[i]=w[i];
        return;
    }
    w[x]='0';
    int lf=0;
    for(int j=1;j<=n;j++){
        if(s[j]<w[x-j+1]){
            dfs1(x+1,sm+j-1,ms);
            lf=1;
            break;
        }
        if(s[j]>w[x-j+1]){
            dfs1(x+1,sm+x,ms);
            lf=1;
            break;
        }
    }
    if(!lf){
        dfs1(x+1,sm+n-1,1);
    }
    lf=0;w[x]='1';
    for(int j=1;j<=n;j++){
        if(s[j]<w[x-j+1]){
            dfs1(x+1,sm+j-1,ms);
            lf=1;
            break;
        }
        if(s[j]>w[x-j+1]){
            dfs1(x+1,sm+x,ms);
            lf=1;
            break;
        }
    }
    if(!lf){
        dfs1(x+1,sm+n-1,1);
    }
}
void solve1(){
    while(T--){
        scanf("%d%d",&n,&m);
        scanf("%s",s+1);
        fl=0;ans=16;
        dfs1(1,0,0);
        if(!fl)puts("Impossible");
        else{
            for(int i=ans;i;i--)putchar(t[i]);
            putchar('\n');
        }
    }
}
void dfs2(int x,int y){
    if(!x)return;
    if(f[x-1][y]==f[x][y]){
        dfs2(x-1,y);
        return;
    }
    putchar('1');
    for(int i=1;i<=x;i++)putchar('0');
    dfs2(x,y-x*(x+1)/2);
}
void solve2(){
    while(T--){
        scanf("%d%d",&n,&m);
        scanf("%s",s+1);
        if(n==1){
            if(m)puts("Impossible");
            else puts("0");
        }
        if(n*(n+1)/2-1>m){
            puts("Impossible");
            continue;
        }
        int mm=n*(n+1)/2-1;
        f[0][0]=0;
        for(int j=1;j<=m;j++)f[0][j]=0x3f3f3f3f;
        for(int i=1;i<n;i++){
            int tt=i*(i+1)/2;
            for(int j=0;j<tt;j++){
                f[i][j]=f[i-1][j];
            }
            for(int j=tt;j<=m;j++){
                f[i][j]=min(f[i-1][j],f[i][j-tt]+i+1);
            }
        }
        ans=0x3f3f3f3f;
        for(int i=mm;i<=m;i+=n-1){
            ans=min(ans,(i-mm)/(n-1)+n+f[n-1][m-i]);
        }
        if(ans==0x3f3f3f3f){
            puts("Impossible");
            continue;
        }
        for(int i=mm;i<=m;i+=n-1){
            if((i-mm)/(n-1)+n+f[n-1][m-i]==ans){
                for(int j=1;j<=n+(i-mm)/(n-1);j++)putchar('0');
                dfs2(n-1,m-i);
                putchar('\n');
                break;
            }
        }
    }
}
void dfs3(int x,int sm,int ms){
    if(x>=ans+1||sm>m)return;
    if(sm==m&&ms){
        ans=x-1;fl=1;
        for(int i=1;i<=ans;i++)t[i]=w[i];
        return;
    }
    w[x]='0';
    int lf=0;
    for(int j=1;j<=n;j++){
        if(s[j]<w[x-j+1]){
            dfs3(x+1,sm+j-1,ms);
            lf=1;
            break;
        }
        if(s[j]>w[x-j+1]){
            dfs3(x+1,sm+x,ms);
            lf=1;
            break;
        }
    }
    if(!lf){
        dfs3(x+1,sm+n-1,1);
    }
    lf=0;w[x]='1';
    for(int j=1;j<=n;j++){
        if(s[j]<w[x-j+1]){
            dfs3(x+1,sm+j-1,ms);
            lf=1;
            break;
        }
        if(s[j]>w[x-j+1]){
            dfs3(x+1,sm+x,ms);
            lf=1;
            break;
        }
    }
    if(!lf){
        dfs3(x+1,sm+n-1,1);
    }
}
void solve(){
    while(T--){
        scanf("%d%d",&n,&m);
        scanf("%s",s+1);
        fl=0;ans=sqrt(m)+5;
        dfs3(1,0,0);
        if(!fl)puts("Impossible");
        else{
            for(int i=ans;i;i--)putchar(t[i]);
            putchar('\n');
        }
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%d%d",&C,&T);
    if(C<=3){
        solve1();
        return 0;
    }
    else if(C<=6){
        solve2();
        return 0;
    }
//    else if(C<=9){
//        solve3();
//        return 0;
//    }
    else{
        solve();
    }
    return 0;
}
