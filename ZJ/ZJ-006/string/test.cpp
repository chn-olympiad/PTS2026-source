#include<bits/stdc++.h>
using namespace std;
inline int read(){
    int w=0;char ch=getchar();
    while(!isdigit(ch)) ch=getchar();
    while(isdigit(ch)) w=w*10+ch-'0',ch=getchar();
    return w;
}
inline int gc(){
    char ch=getchar();
    while(!isdigit(ch)) ch=getchar();
    return ch-'0';
}
int t;
const int N=205,M=3005;
const int T=85;
int n,m;
int s[N];
int kmp[N];
int dis[N],nxt[N][2];
bool vis[T][N][M][2];
int len[T][N][M][2];
bool lstc[T][N][M][2];
struct node{
    short tim,state,val,flag;
}frm[T][N][M][2];
//tim means how many merge we got
node check(){
    for(int i=0;i*(i+1)/2<=m;i++) for(int ii=0;ii<=n;ii++) for(int j=0;j<=m;j++) for(int k=0;k<2;k++){
        frm[i][ii][j][k]={0,0,0,0};
        len[i][ii][j][k]=vis[i][ii][j][k]=0;
    }
    vector<node> q;
    vis[0][0][0][0]=1;
    q.push_back({0,0,0,0});
    int ql=0;
    int ed=0;
    while(ql<q.size()&&!ed){
        node u=q[ql++];
        // printf("nwis %d %d %d %d\n",u.tim,u.state,u.val,u.flag);
        // printf("len %d\n",len[u.tim][u.state][u.val][u.flag]);
        for(int k=0;k<2;k++){
            short nstate=nxt[u.state][k];
            // printf("ldis rdis %d %d\n",(dis[u.state]+1)-dis[nstate],lim-len[u.state][u.val][u.flag]);
            short nt=u.tim+(k?0:((dis[u.state]+1-(u.state==n))-dis[nstate]));
            short nval;
            if(k) nval=u.val+u.tim;
            else nval=u.val+nt;
            nval+=dis[nstate]-(nstate==n);
            short nflag=u.flag||(nstate==n);
            // printf("k %d %d %d %d %d\n",k,nt,nstate,nval,nflag);
            if(nval>m) continue;
            if(!vis[nt][nstate][nval][nflag]){
                vis[nt][nstate][nval][nflag]=1;
                len[nt][nstate][nval][nflag]=len[u.tim][u.state][u.val][u.flag]+1;
                lstc[nt][nstate][nval][nflag]=k;
                frm[nt][nstate][nval][nflag]=u;
                if(nval==m&&nflag){
                    ed=1;break;
                }
                q.push_back({nt,nstate,nval,nflag});
            }
        }
    }
    q.clear();
    node flag={-1,-1,-1,-1};
    for(int ti=0;ti*(ti+1)/2<=m;ti++)for(int i=0;i<=n;i++) if(vis[ti][i][m][1]) flag={ti,i,m,1};
    return flag;
}
void output(node u){
    int nt=u.tim,ns=u.state,nv=u.val,nf=u.flag;
    if(!nt&&!ns&&!nv&&!nf) return;
    node nw=frm[nt][ns][nv][nf];
    output(nw);
    // printf("output %d %d %d %d\n",ns,nv,nf,len[ns][nv][nf]);
    putchar(lstc[nt][ns][nv][nf]+'0');
    // puts("");
}
void solve(){
    dis[1]=1;
    kmp[1]=0;
    for(int i=2;i<=n;i++){
        int u=kmp[i-1];
        while(u&&s[u+1]!=s[i]) u=kmp[u];
        if(s[i]==s[u+1]) kmp[i]=u+1;
        else kmp[i]=0;
        dis[i]=dis[kmp[i]]+1;
    }
    for(int i=0;i<=n;i++){
        int u=i;
        while(u&&(u==n||s[u+1]!=0)) u=kmp[u];
        if(s[u+1]==0) nxt[i][0]=u+1;
        else nxt[i][0]=u;
        u=i;
        while(u&&(u==n||s[u+1]!=1)) u=kmp[u];
        if(s[u+1]==1) nxt[i][1]=u+1;
        else nxt[i][1]=u;
        // printf("nxt %d %d %d\n",i,nxt[i][0],nxt[i][1]);
    }
    node pos=check();
    if(pos.tim==-1){
        puts("Impossible");
        return;
    }
    output(pos);puts("");
}
main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    read();t=read();
    while(t--){
        n=read(),m=read();
        for(int i=1;i<=n;i++){
            s[i]=gc();
        }
        solve();
    }
}