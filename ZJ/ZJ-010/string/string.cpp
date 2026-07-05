#include<bits/stdc++.h>
#define pii pair<int,int>
#define mkp make_pair
#define pb push_back
using namespace std;
const int maxn=205,maxk=3005;
int N,K,P[maxn],Nex[maxn][2],gj[maxn];
string S;
int G[maxn][2],H[maxn][2];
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
#include<bits/extc++.h>
__gnu_pbds::gp_hash_table<int,int> mp[maxn][maxk][2];

// int F[55][505][505][2];
struct node{
    int x,y,z,op;
}Que[30000005];
int F[30000005];
// struct YYZ{
//     int x,y,z,op,v;
// }fm[55][505][505][2];
struct YYZ{
    int pre,v;
}fm[30000005];
char ans[100005];
void chk(node t){
    int x=t.x,y=t.y,z=t.z,op=t.op;
    int len=0;
    while(x||y||z||op){
        int id=mp[x][z][op][y];
        ans[++len]=fm[id].v+'0';
        node p=Que[fm[id].pre];
        x=p.x,y=p.y,z=p.z,op=p.op;
    }
    reverse(ans+1,ans+1+len);
    ans[len+1]=0;
    printf("%s\n",ans+1);
}
int hed,til;
void BFS(){
    hed=0,til=1;
    Que[++til]=(node){0,0,0,0};
    F[til]=1;
    mp[0][0][0][0]=1;
    while(hed^til){
        node t=Que[++hed];
        int x=t.x,y=t.y,z=t.z,op=t.op;
        for(int i=0;i<=1;i++){
            if(!op){
                if(gj[Nex[x][i]]+z+y+G[x][i]+(N-Nex[x][i])*(y+H[x][i])>K) continue;
            }
            if(z+y+G[x][i]<=K){
                int &nn=mp[Nex[x][i]][z+G[x][i]+y][op|(Nex[x][i]==N)][y+H[x][i]];
                if(!nn){
                    nn=++til;
                    Que[til]=(node){Nex[x][i],y+H[x][i],z+G[x][i]+y,op|(Nex[x][i]==N)};
                    F[til]=F[hed]+1;
                    fm[til]=(YYZ){hed,i};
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
    for(int i=0;i<=N;i++){
        gj[i]=0;
        for(int j=i+1;j<=N;j++) gj[i]+=G[j-1][S[j]-'0'];
    }
    // puts("===");
    // for(int i=0;i<=N;i++) printf("! %d %d %d %d %d %d\n",Nex[i][0],Nex[i][1],G[i][0],G[i][1],H[i][0],H[i][1]);
    // for(int i=0;i<=N;i++) for(int j=0;j<=K;j++) for(int k=0;k<=K;k++) F[i][j][k][0]=F[i][j][k][1]=-1;
    for(int i=0;i<=N;i++) for(int j=0;j<=K;j++) mp[i][j][0].clear(),mp[i][j][1].clear();
    BFS();
    // cerr<<til<<'\n';
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin.tie(0)->sync_with_stdio(0);
    int c,T;cin>>c>>T;while(T--) solve();
    return 0;
}