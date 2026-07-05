#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
#define fi first
#define se second
#define pb push_back
#define eb emplace_back
const int M=3005;
const int N=205;
const int mod=998244353;
const int inf=1e9+7;
bool stt;
struct node{
    bool o;
    short x;
    char y;
    short s;
    node(int op=0,int X=0,int Y=0,int S=0){
        o=(bool)op,x=(short)X,y=(char)Y,s=(short)S;
    }
    //int o,x,y,s;
};
int tid,n,m,nx[N][2],fl[N],bj[N][N],tr[N][2],tt[N][2];
short dis[2][N][83][M];
node pre[2][N][83][M];
bool vis[2][N][83][M];
char s[N],ss[M*5],cc[2][N][83][M];
queue<node> q;
bool edd;
void sol(){
    scanf("%d%d",&n,&m);
    scanf("%s",s+1);
    if(n==1&&s[1]=='0'){
        if(m==0) puts("0");
        else puts("Impossible");
        return;
    }
    int tot=0;
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) bj[i][j]=-1;
    for(int i=1;i<=n;i++){
        int op=0;
        for(int j=1;j<=n-i+1;j++){
            if(op) tot++;
            else{
                if(s[i+j-1]>s[j]) break;
                if(s[i+j-1]<s[j]) op=1;
                tot++;
            } 
            bj[i][i+j-1]=op;
        }
    }
    //printf("bj:%d\n",bj[2][3]);
    for(int i=0;i<=n;i++){
        for(int o=0;o<2;o++){
            char ch='0'+o;
            tr[i][o]=0;
            for(int j=1;j<=i;j++){
                if(bj[j][i]==1) tr[i][o]++;
                if(bj[j][i]==0&&s[i-j+2]>ch) tr[i][o]++;
                if(bj[j][i]==0&&s[i-j+2]==ch&&i-j+2<n) tr[i][o]++;
            }
            if(s[1]>ch) tr[i][o]++;
            if(s[1]==ch&&n>1) tr[i][o]++;
            //printf("tr:%d %d %d\n",i,o,tr[i][o]);
        }
    }
    if(tot>m){
        puts("Impossible");
        return;
    }
    fl[1]=0;
    for(int i=2;i<=n;i++){
        int j=fl[i-1];
        while(j&&s[j+1]!=s[i]) j=fl[j];
        fl[i]=j+(s[j+1]==s[i]?1:0);
        //printf("fail:%d %d\n",i,fl[i]);
    }
    for(int i=1;i<=n+1;i++){
        nx[i-1][0]=nx[i-1][1]=0;
        for(int o=0;o<2;o++){
            if(s[i]-'0'==o) nx[i-1][o]=i;
            else nx[i-1][o]=nx[fl[i-1]][o];
        }
    }
    for(int x=0;x<=n;x++){
        for(int o=0;o<2;o++){
            int tx=nx[x][o];
            char ch='0'+o;
            int ty=0;
            if(tx>x) tt[x][o]=0;
            else if(tx==0){
                for(int i=1;i<=x;i++){
                    if(bj[i][x]==1) ty++;
                    if(bj[i][x]==0&&s[x-i+2]>ch) ty++;
                }
                if(s[1]>ch) ty++;
            }else{
                for(int i=1;i<=x+1-tx;i++){
                    if(bj[i][x]==1) ty++;
                    if(bj[i][x]==0&&s[x-i+2]>ch) ty++;
                }    
            }
            tt[x][o]=ty;
        }
    }
    //for(int i=0;i<=n;i++) for(int o=0;o<2;o++) printf("nx:%d %d %d\n",i,o,nx[i][o]);
    memset(dis,0x3f,sizeof(dis));
    memset(vis,0,sizeof(vis));
    //return;
    dis[0][0][0][0]=0,vis[0][0][0][0]=1,q.push({0,0,0,0});
    while(!q.empty()){
        node ns=q.front();q.pop();
        int op=ns.o,x=ns.x,y=ns.y,k=ns.s,d=dis[op][x][y][k];
        for(int o=0;o<2;o++){
            char ch='0'+o;
            int to=op,tx=nx[x][o],ty=y,tk=k;
            tk+=y+tr[x][o],ty+=tt[x][o];
            if(tx==n) to=1;
            if(tk>m) continue;
            // if(ty>70){
            //     printf("txty:%d %d %d %d %d %d\n",x,o,tt[x][o],tx,ty,tk);
            //     //cerr<<"!!!\n";
            // }
            if(vis[to][tx][ty][tk]) continue;
            vis[to][tx][ty][tk]=1,dis[to][tx][ty][tk]=d+1;
            cc[to][tx][ty][tk]=ch,pre[to][tx][ty][tk]=ns;
            q.push({to,tx,ty,tk});
        }
    }
    int ans=10000;node nw={0,0,0,0};
    for(int i=0;i<=n;i++) for(int j=0;j<=80;j++){
        if(dis[1][i][j][m]<ans) ans=dis[1][i][j][m],nw={1,i,j,m};
    } 
    if(ans==10000) puts("Impossible");
    else{
        int i=ans;
        while(i){
            int op=nw.o,x=nw.x,y=nw.y,k=nw.s;
            //printf("i:%d %d %d %d %d\n",i,op,x,y,k);
            ss[i]=cc[op][x][y][k],nw=pre[op][x][y][k],i--;
        }
        for(int i=1;i<=ans;i++) putchar(ss[i]);
        puts("");
        int sum=0;
        for(int i=1;i<=ans;i++){
            int op=0;
            for(int j=1;j<=ans-i+1;j++){
                if(op) sum++;
                else{
                    if(j>n) break;
                    if(ss[i+j-1]>s[j]) break;
                    if(ss[i+j-1]<s[j]) op=1;
                    if(j<n||op) sum++;
                } 
            }
        }
        //printf("sum:%d %d\n",sum,m);
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int T=1;
    scanf("%d%d",&tid,&T);
    while(T--) sol();
    //cerr<<((&stt)-(&edd))/1024/1024<<'\n';
    return 0;
}