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
int n,m;
int s[N];
int kmp[N];
int dis[N],nxt[N][2];
int vis[N][M][2];
int len[N][M][2],lstc[N][M][2];
struct node{
    int state,val,flag;
}frm[N][M][2];
int check(int lim){
    for(int i=0;i<=n;i++) for(int j=0;j<=m;j++) for(int k=0;k<2;k++){
        vis[i][j][k]=len[i][j][k]=lstc[i][j][k]=0;
        frm[i][j][k]={0,0,0};
    }
    queue<node> q;
    vis[0][0][0]=1;
    q.push({0,0,0});
    while(q.size()){
        node u=q.front();q.pop();
        if(len[u.state][u.val][u.flag]>=lim) continue;
        // printf("nwis %d %d %d\n",u.state,u.val,u.flag);
        // printf("len %d\n",len[u.state][u.val][u.flag]);
        for(int k=0;k<2;k++){
            int nstate=nxt[u.state][k];
            // printf("ldis rdis %d %d\n",(dis[u.state]+1)-dis[nstate],lim-len[u.state][u.val][u.flag]);
            int nval=((dis[u.state]+1-(u.state==n))-dis[nstate])*(lim-len[u.state][u.val][u.flag]);
            if(k) nval=0;
            nval+=u.val;
            nval+=dis[nstate]-(nstate==n);
            int nflag=u.flag||(nstate==n);
            // printf("k %d %d %d %d\n",k,nstate,nval,nflag);
            if(nval>m) continue;
            if(!vis[nstate][nval][nflag]){
                vis[nstate][nval][nflag]=1;
                len[nstate][nval][nflag]=len[u.state][u.val][u.flag]+1;
                lstc[nstate][nval][nflag]=k;
                frm[nstate][nval][nflag]=u;
                q.push({nstate,nval,nflag});
            }
        }
    }
    int flag=-1;
    for(int i=0;i<=n;i++) if(vis[i][m][1]) flag=i;
    return flag;
}
void output(int ns,int nv,int nf){
    if(!ns&&!nv&&!nf) return;
    node u=frm[ns][nv][nf];
    output(u.state,u.val,u.flag);
    // printf("output %d %d %d %d\n",ns,nv,nf,len[ns][nv][nf]);
    putchar(lstc[ns][nv][nf]+'0');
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
    int l=n,r=(n+1)*m*2+1;
    // printf("pos is %d\n",check(6));
    // output(0,17,1);
    // while(l<r){
    //     int mid=(l+r)>>1;
    //     if(check(mid)!=-1) r=mid;
    //     else l=mid+1;
    // }
    // check(2);
    for(int i=l;i<=r;i++){
        if(check(i)!=-1){
            l=r=i;
            // printf("Len is %d\n",i);
            break;
        }
    }
    // printf("l is %d\n",l);
    if(r==(n+1)*m*2+1){
        puts("Impossible");
        return;
    }

    int pos=check(l);
    output(pos,m,1);
    for(int i=1;i<=l-len[pos][m][1];i++) putchar('1');
    puts("");
}
main(){
    read();t=read();
    while(t--){
        n=read(),m=read();
        for(int i=1;i<=n;i++){
            s[i]=gc();
        }
        solve();
    }
}