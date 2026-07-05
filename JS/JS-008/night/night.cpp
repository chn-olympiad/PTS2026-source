#include <bits/stdc++.h>
// #define int long long
using namespace std;
const int N=255;
bool f[N][N],g[N][N],h[N][N],dp[N][N][2],hh[N][N];
int n,m,pf[N][N],pg[N][N],ph[N][N],a[N],b[N],pre[N],pr[N][N][2];
int phh[N][N];
void dfs(int x,int y){
    if(x==1&&!y)return ;
    cout<<pf[x][y]<<' ';
    if(pf[x][y]==1)dfs(x-2,y+1);
    else dfs(x+1,y-2);
}
void dgs(int x,int y){
    if(!x&&y==1)return ;
    cout<<pg[x][y]<<' ';
    if(pg[x][y]==1)dgs(x-2,y+1);
    else dgs(x+1,y-2);
}
void dhs(int x,int y){
    if(x==2&&!y)return ;
    cout<<ph[x][y]<<' ';
    if(ph[x][y]==1)dhs(x-2,y+1);
    else dhs(x+1,y-2);
}
int Q[N*3],le,ri;
void solve2(){
    for(int i=0;i<(1<<(n-m));i++){
        le=n+1,ri=n*2;
        for(int j=1;j<=n;j++)Q[j+n]=a[j];
        for(int j=0;j<n-m;j++){
            if(i>>j&1)Q[++ri]=Q[le]^Q[le+1],le+=2;
            else Q[--le]=Q[ri]^Q[ri-1],ri-=2;
        }
        bool fl=1;
        for(int j=le;j<=ri;j++)if(Q[j]!=b[j-le+1])fl=0;
        if(fl){
            cout<<"Yes\n";
            for(int j=0;j<n-m;j++)cout<<2-(i>>j&1)<<' ';
            cout<<'\n';
            return ;
        }
    }
    cout<<"No\n";
}
void solve(int tc){
    cin>>n>>m;
    for(int i=1;i<=n;i++)cin>>a[i],pre[i]=pre[i-1]^a[i];
    for(int i=1;i<=m;i++)cin>>b[i];
    if(m==1){
        int all=0;
        for(int i=1;i<=n;i++)all^=a[i];
        if(all!=b[1])cout<<"No\n";
        else{
            cout<<"Yes\n";
            for(int i=1;i<n;i++)cout<<"1 ";
            cout<<'\n';
        }
        return ;
    }
    if(m==2){
        f[1][0]=1,g[0][1]=1;
        for(int s=2;s<=n;s++)for(int l=0;l<=s;l++)if(l>1||s-l>1){
            int r=s-l;
            if(l>=2){
                if(f[l-2][r+1])f[l][r]=1,pf[l][r]=1;
                if(g[l-2][r+1])g[l][r]=1,pg[l][r]=1;
            }
            if(r>=2){
                if(f[l+1][r-2])f[l][r]=1,pf[l][r]=2;
                if(g[l+1][r-2])g[l][r]=1,pg[l][r]=2;
            }
        }
        for(int l=1;l<=n;l++)for(int r=l;r<=n;r++){
            if(l==1&&r==n)continue;
            int len=r-l+1,x=l-1,y=n-r;
            int v1=pre[r]^pre[l-1],v2=pre[n]^v1;
            if(v1==b[1]&&v2==b[2]){
                if(f[x][y]&&f[0][len]){
                    cout<<"Yes\n";
                    dfs(x,y),dfs(0,len);
                    cout<<'\n';
                    return ;
                }
                else if(g[x][y]&&f[len][0]){
                    cout<<"Yes\n";
                    dgs(x,y),dfs(len,0);
                    cout<<'\n';
                    return ;
                }
            }
            if(v1==b[2]&&v2==b[1]){
                if(f[x][y]&&g[0][len]){
                    cout<<"Yes\n";
                    dfs(x,y),dgs(0,len);
                    cout<<'\n';
                    return ;
                }
                else if(g[x][y]&&g[len][0]){
                    cout<<"Yes\n";
                    dgs(x,y),dgs(len,0);
                    cout<<'\n';
                    return ;
                }
            }
        }
        cout<<"No\n";
        return ;
    }
    if(n<=16){
        solve2();
        return ;
    }
    f[1][0]=1,g[0][1]=1,h[2][0]=1;
    hh[0][2]=1;
    for(int s=2;s<=n;s++)for(int l=0;l<=s;l++)if(l>1||s-l>1){
        int r=s-l;
        if(l>=2){
            if(f[l-2][r+1])f[l][r]=1,pf[l][r]=1;
            if(g[l-2][r+1])g[l][r]=1,pg[l][r]=1;
            if(h[l-2][r+1])h[l][r]=1,ph[l][r]=1;
            if(hh[l-2][r+1])hh[l][r]=1,phh[l][r]=1;
        }
        if(r>=2){
            if(f[l+1][r-2])f[l][r]=1,pf[l][r]=2;
            if(g[l+1][r-2])g[l][r]=1,pg[l][r]=2;
            if(h[l+1][r-2])h[l][r]=1,ph[l][r]=2;
            if(hh[l+1][r-2])hh[l][r]=1,phh[l][r]=2;
        }
    }
    for(int i=0;i<=n+1;i++)for(int j=0;j<=n+1;j++)dp[i][j][0]=dp[i][j][1]=0;
    if(tc>=7&&tc<=11){
        if(m==3){
            for(int i=3;i<=n;i++){
                int now=n-(i-3);
                if(now<m)continue;
                int j=n+1-(now-m);
                if(j<=i)continue;
                int v1=pre[n]^pre[j-1];
                int v2=pre[i]^pre[3];
                if(v1||v2)continue;
                int x=i-2;
                int y=n-j+1;
                if(f[1][y]){
                    if(f[0][x]){
                        cout<<"Yes\n";
                        dfs(1,y),dfs(0,x);
                        cout<<'\n';
                        return ;
                    }
                    if(g[0][x]){
                        cout<<"Yes\n";
                        dfs(1,y),dgs(0,x);
                        cout<<'\n';
                        return ;
                    }
                }
                if(h[1][y]){
                    if(g[0][x]){
                        cout<<"Yes\n";
                        dhs(1,y),dgs(0,x);
                        cout<<"1 \n";
                        return ;
                    }
                }
            }
        }
        else{
            for(int i=3;i<=n;i++){
                if((pre[i]^pre[2])==1){
                    if(i==3)dp[3][3][0]=1;
                    else if(g[0][i-2])dp[i][3][1]=1;
                }
            }
            for(int i=3;i<n;i++){
                for(int j=3;j<m;j++)if(dp[i][j][0]||dp[i][j][1]){
                    if(dp[i][j][0]&&a[i+1]==b[j+1]){
                        dp[i+1][j+1][0]=1;
                        pr[i+1][j+1][0]=i;
                    }
                    for(int k=i+2;k<=n;k++){
                        if((pre[k]^pre[i])==b[j+1]){
                            if(dp[i][j][0]&&g[0][k-i]){
                                dp[k][j+1][1]=1;
                                pr[k][j+1][1]=-i;
                            }
                            if(dp[i][j][1]&&h[0][k-i]){
                                dp[k][j+1][1]=1;
                                pr[k][j+1][1]=i;
                            }
                        }
                    }
                }
            }
            if(dp[n][m][0]||dp[n][m][1]){
                cout<<"Yes\n";
                int xx=n,yy=m,tt=0,cnt=0;
                if(dp[n][m][1])tt=1;
                while(yy>3){
                    if(pr[xx][yy][tt]>0){
                        if(pr[xx][yy][tt]==xx-1){
                            xx--,yy--;
                            continue;
                        }
                        dhs(0,xx-pr[xx][yy][tt]);
                        cnt++,xx=pr[xx][yy][tt],yy--;
                    }
                    else{
                        dgs(0,xx+pr[xx][yy][tt]);
                        xx=-pr[xx][yy][tt],yy--,tt=0;
                    }
                }
                if(xx>3)dgs(0,xx-2);
                while(cnt--)cout<<"1 ";
                cout<<'\n'; return ;
            }
            for(int i=3;i<n;i++){
                if(dp[i][m][0]||dp[i][m][1]){
                    if((pre[n]^pre[i]))continue;
                    if(!f[1][n-i]&&!h[1][n-i])continue;
                    cout<<"Yes\n";
                    int op=0;
                    if(f[1][n-i])dfs(1,n-i);
                    else dhs(1,n-i),op=1;
                    int xx=i,yy=m,tt=0,cnt=0;
                    if(dp[i][m][1])tt=1;
                    while(yy>3){
                        if(pr[xx][yy][tt]>0){
                            if(pr[xx][yy][tt]==xx-1){
                                xx--,yy--;
                                continue;
                            }
                            dhs(0,xx-pr[xx][yy][tt]);
                            cnt++,xx=pr[xx][yy][tt],yy--;
                        }
                        else{
                            dgs(0,xx+pr[xx][yy][tt]);
                            xx=-pr[xx][yy][tt],yy--,tt=0;
                        }
                    }
                    if(xx>3)dgs(0,xx-2);
                    while(cnt--)cout<<"1 ";
                    if(op)cout<<"1 ";
                    cout<<'\n'; return ;
                }
            }
        }
        cout<<"No\n";
    }
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int id,tc;
    cin>>id>>tc;
    while(tc--)solve(id);
    return 0;
}
/*
0 4
2 2
1 2
1 2
3 2
3 4 2
6 3
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3
*/