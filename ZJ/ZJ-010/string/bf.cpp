#include<bits/stdc++.h>
using namespace std;
const int maxn=205,maxk=3005;
int N,K,P[maxn],Nex[maxn][2];
string S;
int F[55][505][505][2],G[maxn][2],H[maxn][2];
bool cmp(int l,int r,char x){
    int i=1;
    while(l<=r&&i<=N){
        if(S[i]==S[l]) {i++;l++;continue;}
        if(S[i]<S[l]) return 0;
        if(S[i]>S[l]) return 1;
    }
    if(i>N) return 0;
    if(i==N){
        if(S[i]<=x) return 0;
        return 1;
    }
    if(S[i]<x) return 0;
    return 1;
}
struct node{
    int x,y,z,op;
}Que[50*505*505];
struct YYZ{
    int x,y,z,op,v;
}fm[55][505][505][2];
char ans[100005];
void chk(node t){
    int x=t.x,y=t.y,z=t.z,op=t.op;
    int len=0;
    while(x||y||z||op){
        YYZ p=fm[x][y][z][op];
        x=p.x,y=p.y,z=p.z,op=p.op;
        ans[++len]=p.v+'0';
    }
    reverse(ans+1,ans+1+len);
    ans[len+1]=0;
    printf("%s\n",ans+1);
}
void BFS(){
    int hed=0,til=1;
    Que[++til]=(node){0,0,0,0};
    F[0][0][0][0]=0;
    while(hed^til){
        node t=Que[++hed];
        int x=t.x,y=t.y,z=t.z,op=t.op;
        for(int i=0;i<=1;i++){
            if(z+y+G[x][i]<=K){
                int &pp=F[Nex[x][i]][y+H[x][i]][z+G[x][i]+y][op|(Nex[x][i]==N)];
                if(pp==-1){
                    pp=F[x][y][z][op]+1;
                    Que[++til]=(node){Nex[x][i],y+H[x][i],z+G[x][i]+y,op|(Nex[x][i]==N)};
                    fm[Nex[x][i]][y+H[x][i]][z+G[x][i]+y][op|(Nex[x][i]==N)]=(YYZ){x,y,z,op,i};
                    if(z+y+G[x][i]==K&&(op|(Nex[x][i]==N))){
                        chk(Que[til]);
                        return;
                    }
                }
            }
        }
    }
    puts("Impossible");
}
void solve(){
    memset(G,0,sizeof G);
    memset(H,0,sizeof H);
    memset(Nex,0,sizeof Nex);
    memset(P,0,sizeof P);
    cin>>N>>K>>S;S=" "+S+"*";
    P[1]=0;
    for(int i=2,j=0;i<=N;i++){
        while(j&&S[i]!=S[j+1]) j=P[j];
        if(S[i]==S[j+1]) j++;
        P[i]=j;
    }
    for(int i=0;i<=N;i++){
        for(int x=0;x<=1;x++){
            int t=i;
            while(t&&S[t+1]!=x+'0') t=P[t];
            if(S[t+1]==x+'0') t++;
            Nex[i][x]=t;
        }
    }
    for(int i=0;i<=N;i++){
        for(int x=0;x<=1;x++){
            G[i][x]=0;
            for(int j=1;j<=i+1;j++){
                if(cmp(j,i,x+'0')) {
                    G[i][x]++;
                    if(j<=i+1-Nex[i][x]) H[i][x]++;
                }
            }
        }
    }
    // puts("===");
    // for(int i=0;i<=N;i++) printf("! %d %d %d %d %d %d\n",Nex[i][0],Nex[i][1],G[i][0],G[i][1],H[i][0],H[i][1]);
    for(int i=0;i<=N;i++) for(int j=0;j<=K;j++) for(int k=0;k<=K;k++) F[i][j][k][0]=F[i][j][k][1]=-1;
    BFS();
}
int main(){
    cin.tie(0)->sync_with_stdio(0);
    int c,T;cin>>c>>T;while(T--) solve();
    return 0;
}