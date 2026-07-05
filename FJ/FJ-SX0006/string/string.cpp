#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
using namespace std;
int n,m;
char s[205];

int nxt[205];
int w[205], c[205];
int ch[205][2];

const int DD=130;
int g[55][2][2005][135];

struct Node{
    int u,f,x,y;
};queue<Node> qu;
Node fr[55][2][2005][135];
bool cc[55][2][2005][135];

void pr(int u,int f,int x,int y){
    if (!g[u][f][x][y]) return ;
    // puts("Err:pr");
    auto Nd=fr[u][f][x][y];
    pr(Nd.u,Nd.f,Nd.x,Nd.y);
    putchar('0'+cc[u][f][x][y]);
    return ;
}

void Solve(){
    scanf("%d %d",&n,&m);
    scanf("%s",s+1);
    nxt[0]=-1; c[0]=1; w[0]=(s[1]=='1');
    for (int i=1;i<=n;i++){
        int p=nxt[i-1];
        while (~p&&s[p+1]!=s[i]) p=nxt[p];
        nxt[i]=p+1;
        w[i]=w[nxt[i]]+(s[i+1]=='1');
        c[i]=c[nxt[i]]+(i!=n);
    }
    for (int i=0;i<=n;i++){
        int p; p=i;
        while (~p&&s[p+1]!='0') p=nxt[p];
        ch[i][0]=p+1;
        p=i;
        while (~p&&s[p+1]!='1') p=nxt[p];
        ch[i][1]=p+1;
    }
    memset(g,0x3f,sizeof(g));
    while (!qu.empty()) qu.pop();
    g[0][0][0][0]=0; qu.push((Node){0,0,0,0});

    // for (int i=0;i<=n;i++) printf("<%d %d %d %d>\n",w[i],c[i],ch[i][0],ch[i][1]);

    // puts("Flag");
    while (!qu.empty()){
        Node Nd=qu.front(); qu.pop();
        int u=Nd.u, f=Nd.f, x=Nd.x, y=Nd.y,
            u_=Nd.u, f_=Nd.f, x_=Nd.x, y_=Nd.y;
        // printf("%d(%d %d) %d %d %d>>>\n",u,ch[u][0],ch[u][1],f,x,y);
        if (f&&x==m) return pr(u,f,x,y), puts(""), void();
        #define fnow g[u][f][x][y]
        #define fto g[u_][f_][x_][y_]
        #define frto fr[u_][f_][x_][y_]
        #define ccto cc[u_][f_][x_][y_]
        u_=ch[u][0], f_=(f|(ch[u][0]==n)), x_=x+y+c[u]-(u_==n), y_=y+w[u];
        // printf("    %d %d %d %d>>0 >\n",u_,f_,x_,y_);
        if (!(x_>m||y_>DD)){
            if (fto==inf){
                frto=Nd; fto=fnow+1; ccto=0;
                qu.push((Node){u_,f_,x_,y_});
        }}
        u_=ch[u][1], f_=(f|(ch[u][1]==n)), x_=x+y+w[u]-(u_==n), y_=y;
        // printf("    %d %d %d %d>>1 >\n",u_,f_,x_,y_);
        if (!(x_>m||y_>DD)){
            if (fto==inf){
                frto=Nd; fto=fnow+1; ccto=1;
                qu.push((Node){u_,f_,x_,y_});
        }}
    }
    return puts("Impossible"), void();
}

int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,t; scanf("%d %d",&c,&t);
    while (t--) Solve();
    return 0;
}
/*
00001010000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000
00000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000001000010
*/