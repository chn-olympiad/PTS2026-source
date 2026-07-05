#include<bits/stdc++.h>
using namespace std;
#define pii pair<int,int>
#define fr first 
#define sc second 
#define mk make_pair
bool AAA;
const int MAXN=3010,N=20010;
int read(){int x=0,f=1;char c=getchar();while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}while(c>='0'&&c<='9')x=(x<<1)+(x<<3)+(c^48),c=getchar();return x*f;}
int n,k,a[MAXN];
int f[MAXN][N][2];
struct node{short i,j;bool o,x;bool operator<(const node&G)const{return i<G.i;}}g[MAXN][N][2];
int t[N][2],fail[N],id[N],dep[N],cnt,pos;
int val[MAXN][MAXN];
queue<int>Q;
queue<node>q;
bool vs[MAXN][N][2];
void init(){
    for(int i=1;i<=cnt;i++)t[i][0]=t[i][1]=fail[i]=id[i]=dep[i]=0;
    cnt=pos=1;
    for(int x=1;x<=n;x++){
        pos=1;
        for(int i=x;i>=1;i--){
            if(!t[pos][a[i]])t[pos][a[i]]=++cnt,dep[cnt]=dep[pos]+1,id[cnt]=i;
            pos=t[pos][a[i]];
        }
    }
    t[0][0]=t[0][1]=1,fail[1]=0;
    Q.push(1);
    while(!Q.empty()){
        int u=Q.front();Q.pop();
        for(int i=0;i<2;i++){
            int v=t[u][i];
            if(!v)t[u][i]=t[fail[u]][i];
            else Q.push(v),fail[v]=t[fail[u]][i];
        }
    }
}

int as[N],m,pm[N];
bool chk(){
    int num=0;bool fl=0;
    for(int i=m;i>=1;i--){
        for(int j=i;j<=m;j++){
            if(as[j]==a[1+j-i]&&1+j-i==n){fl=1;break;}
            if(as[j]==a[1+j-i])num++;
            else if(as[j]<a[1+j-i]){num+=m-j+1;break;}
            else break;
        }
        pm[i]=num;
    }
    return num==k;
}
void dfs(int i,int j,int op){
    while(f[i][j][op]){
        node tmp=g[i][j][op];
        putchar(tmp.x+'0');
        i=tmp.i,j=tmp.j,op=tmp.o;
    }
}
void slv(){m=0;
    n=read(),k=read();
    for(int i=1;i<=n;i++){
        char c=getchar();while(c!='0'&&c!='1')c=getchar();
        a[i]=c-'0';
    }
    init();
    for(int i=1;i<=n;i++){
        for(int j=i;j<=n;j++){
            if(a[j]==a[1+(j-i)])val[i][j]=-1;
            else{
                int tmp=a[j]<a[1+(j-i)]?n+1:j-i;
                while(j<=n)val[i][j]=tmp,j++;
            }
        }
    }
    dep[1]=1;
    if(a[1])val[0][0]=n+1;else val[0][0]=0;
    memset(f,0x3f,sizeof(f));
    memset(vs,0,sizeof(vs));
    f[0][1][0]=0;
    q.push((node){0,1,0});
    int T=0;
    while(!q.empty()){
        int i=q.front().i,u=q.front().j,op=q.front().o;q.pop();
        if(vs[i][u][op])continue;vs[i][u][op]=1;
        if(i==k&&op==1){
            T=u;
            break;
        }
        for(int x=0;x<2;x++){
            int v=t[u][x],I=id[v],dk=0;
            if(val[I][I+dep[v]-1]>n)dk=f[i][u][op]+1;
            else if(val[I][I+dep[v]-1]!=-1)dk=val[I][I+dep[v]-1];
            else {
                if(I+dep[v]-1==n)dk=n-1;
                else if(dep[v]==f[i][u][op]+1)dk=dep[v];
                else{
                    if((!a[I+dep[v]])<a[1+dep[v]])dk=f[i][u][op]+1;
                    else dk=dep[v];
                }
            }
            if(i+dk<=k&&f[i][u][op]+1<f[i+dk][v][op||v==pos]){
                f[i+dk][v][op||v==pos]=f[i][u][op]+1;
                g[i+dk][v][op||v==pos]=(node){i,u,op,x};
                q.push((node){i+dk,v,op||v==pos});
            }
        }
    }
    while(!q.empty())q.pop();
    if(!T)puts("Impossible");
    else{
        int i=k,j=T,op=1;
        while(f[i][j][op]){
            node tmp=g[i][j][op];
            putchar(tmp.x+'0');
            as[++m]=tmp.x;
            i=tmp.i,j=tmp.j,op=tmp.o;
        }
        puts("");
    }
}
bool BBB;
signed main(){
    freopen("string.in","r",stdin);freopen("string.out","w",stdout);
    int __=read(),_=read();while(_--)
    slv();
    cerr<<clock()*1.0/CLOCKS_PER_SEC<<"s\n"<<((&AAA)-(&BBB))/1024.0/1024<<"MB\n";
    return 0;
}