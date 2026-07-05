#include <bits/stdc++.h>
using namespace std;
const int N=100010;
int c,n,m,d[N],f[N][17],lg[N];
vector<int>v[N];
void dfs(int x,int fa){
    d[x]=d[fa]+1;
    f[x][0]=fa;
    for(int u:v[x]){
        if(u==fa)continue;
        dfs(u,x);
    }
}
int lca(int x,int y){
    if(d[x]<d[y])swap(x,y);
    while(d[x]>d[y])x=f[x][lg[d[x]-d[y]]];
    if(x==y)return x;
    for(int i=16;i>=0;i--)
        if(f[x][i]!=f[y][i])
            x=f[x][i],y=f[y][i];
    return f[x][0];
}
bool ans2(){
    for(int i=1;i<n;i++){
        int x,y;
        scanf("%d%d",&x,&y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    scanf("%d",&m);
    dfs(1,0);
    for(int j=1;j<=16;j++){
        for(int i=1;i<=n;i++){
            f[i][j]=f[f[i][j-1]][j-1];
        }
    }
    while(m--){
        int s,t,ox,oy,r;
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        if(ox==0&&oy==0)printf("%d\n",(s==t));
        else if(ox==0||oy==0)printf("1\n");
        else {int l=lca(s,t);printf("%d\n",d[s]+d[t]-d[l]-d[f[l][0]]);}
    }
    return 0;
}
bool ans1(){
    int rt=0,LLLLXL=0,LLLLYL=0;
    if(n<=2)rt=1;
    for(int i=1;i<n;i++){
        int x,y;
        scanf("%d%d",&x,&y);
        v[x].push_back(y);
        v[y].push_back(x);
        if(i==2){
            rt=(LLLLXL==x||LLLLYL==x?x:y);
        }
        LLLLXL=x;LLLLYL=y;
    }
    scanf("%d",&m);
    while(m--){
        int s,t,ox,oy,r;
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        if(ox==0&&oy==0){
            if(s==rt)printf("%d\n",(t==rt?1:r>=2));
            else if(t==rt)printf("%d\n",(s==rt?1:r>=2));
            else printf("%d\n",(s==t?1:r>=3));
        }
        else if(ox==0||oy==0){
            if(s==rt&&t==rt)printf("1\n");
            else if(s==rt||t==rt)printf("%d\n",1+(r>=2));
            else printf("%d\n",1+(r>=2)+(r>=3));
        }
        else{
            if(s==rt&&t==rt)printf("1\n");
            else if(s==rt||t==rt)printf("%d\n",2+2*(r>=2));
            else printf("%d\n",3+4*(r>=2)+2*(r>=3));
        }
    }
    return 0;
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d%d",&c,&n);
    for(int i=2;i<=n;i++)lg[i]=lg[i>>1]+1;
    if(c==1)return ans1();
    if(c==2)return ans2();
    return 0;
}