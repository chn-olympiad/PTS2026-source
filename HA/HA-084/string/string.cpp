#include <bits/stdc++.h>
using namespace std;
const int N=205,M=135,K=3005,inf=1e9;
bool st1;
int id,t,n,k,w[K*5],mxs,tt[N],dp[2][M][K][N],mk[2][M][K],f1[N],f2[N],d[N],g1[2],g2[2];
short lst1[2][M][K][N],lst2[2][M][K][N],lst3[2][M][K][N];
bool lop[2][M][K][N],lp[2][M][K][N];
bool st2;
struct msg{
    int x,sm;
    friend bool operator<(msg a,msg b){
        return a.sm>b.sm;
    }
};
bool chk(int l,int r,int a,int b){
    for(int i=0;i<=r-l;i++)if(w[l+i]!=w[a+i])return 0;
    return 1;
}
bool cmp(int l,int r,int a,int b){
    int k=min(r-l,b-a);
    for(int i=0;i<=k;i++)if(w[l+i]!=tt[a+i])return w[l+i]<tt[a+i];
    return r-l<b-a;
}
void get(int i){
    for(int j=1;j<=i;j++){
        if(chk(j,i-1,1,i-j)&&w[i-j+1]!=w[i]){
            f1[i]=i-j+1;
            w[i]^=1;
            for(int k=1;k<j;k++)f2[i]+=cmp(k,i,1,n);
            w[i]^=1;
            break;
        }
    }
    if(!f1[i]){
        w[i]^=1;
        for(int k=1;k<=i;k++)f2[i]+=cmp(k,i,1,n);
        w[i]^=1;
    }
}
void gx(int op,int a,int b,int c,int sm,int so,int s1,int s2,int s3,int s4){
    if(b>k)return;
    if(sm>inf)return;
    if(a>=M)return;
    mxs=max(mxs,a);
    if(sm>=dp[op][a][b][c])return;
    dp[op][a][b][c]=sm;
    mk[op][a][b]=1;
    lst1[op][a][b][c]=s1;
    lst2[op][a][b][c]=s2;
    lst3[op][a][b][c]=s3;
    lop[op][a][b][c]=s4;
    lp[op][a][b][c]=so;
}
vector<int>rs;
void solve(int op,int x,int y,int z){
    if(op==0&&x==0&&y==0&&z==0)return;
    rs.push_back(lop[op][x][y][z]);
    solve(lp[op][x][y][z],lst1[op][x][y][z],lst2[op][x][y][z],lst3[op][x][y][z]);
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>id>>t;
    while(t--){
        memset(f1,0,sizeof(f1));
        memset(f2,0,sizeof(f2));
        memset(d,0,sizeof(d));
        memset(dp,0x3f,sizeof(dp));
        memset(mk,0,sizeof(mk));
        cin>>n>>k;
        for(int i=1;i<=n;i++){
            char c;
            cin>>c;
            w[i]=c-'0';
            tt[i]=w[i];
        }
        for(int i=1;i<=n;i++)get(i);
        for(int i=1;i<=n;i++){
            for(int j=1;j<=i;j++){
                d[i]+=cmp(j,i,1,n);
            }
           /// cout<<i<<" "<<f1[i]<<" "<<f2[i]<<" "<<d[i]<<endl;
        }
        w[n+1]=0;
        get(n+1);
        g1[1]=f1[n+1];g2[1]=f2[n+1];
        w[n+1]=1;
        f2[n+1]=f1[n+1]=0;
        get(n+1);
        g1[0]=f1[n+1];g2[0]=f2[n+1];
        dp[0][0][0][0]=0;
        //cerr<<g1[1]<<" "<<g2[1]<<endl;
        mk[0][0][0]=1;
        for(int op=0;op<2;op++){
            for(int i=0;i<M;i++){
                for(int j=0;j<=k;j++){
                    if(!mk[op][i][j])continue;
                    for(int u=n-1;u>=0;u--){
                        gx(op|(u==n-1),i,j+i+d[u+1],u+1,dp[op][i][j][u]+1,op,i,j,u,w[u+1]);
                        gx(op,i+f2[u+1],j+i+f2[u+1]+d[f1[u+1]],f1[u+1],dp[op][i][j][u]+1,op,i,j,u,w[u+1]^1);
                    }
                    for(int u=0;u<2;u++){
                        gx(op,i+g2[u],j+i+g2[u]+d[g1[u]],g1[u],dp[op][i][j][n]+1,op,i,j,n,u);
                    }
                    for(int u=n-1;u>=0;u--){
                        gx(op|(u==n-1),i,j+i+d[u+1],u+1,dp[op][i][j][u]+1,op,i,j,u,w[u+1]);
                        gx(op,i+f2[u+1],j+i+f2[u+1]+d[f1[u+1]],f1[u+1],dp[op][i][j][u]+1,op,i,j,u,w[u+1]^1);
                    }
                    // for(int u=0;u<=n;u++){
                    //     cout<<op<<" "<<i<<" "<<j<<" "<<u<<" "<<dp[op][i][j][u]<<endl;
                    // }
                }
            }
        }
        cerr<<mxs<<endl;
        int res=inf,ti=0,tj=0;
        for(int i=0;i<M;i++){
            for(int j=0;j<=n;j++){
                if(dp[1][i][k][j]<res){
                    res=dp[1][i][k][j];
                    ti=i;tj=j;
                }
            }
        }
        if(res>=inf)cout<<"Impossible\n";
        else{
            rs.clear();
            solve(1,ti,k,tj);
            reverse(rs.begin(),rs.end());
            for(auto c:rs)cout<<c;
            cout<<endl;
            int idx=0;
            // for(auto c:rs)w[++idx]=c;
            // for(int i=1;i<=idx;i++){
            //     for(int j=i;j<=idx;j++){
            //         k-=cmp(i,j,1,n);
            //   //      cerr<<i<<" "<<j<<" "<<cmp(i,j,1,n)<<endl;
            //     }
            // }
            //assert(k==0);
        }
    }
    cerr<<(clock()*1.0/CLOCKS_PER_SEC)<<" "<<((&st1)-(&st2))*1.0/1024/1024<<endl;
}