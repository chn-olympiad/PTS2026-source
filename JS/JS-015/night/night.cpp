#include<bits/stdc++.h>
#define re return
#define int long long
#define rep(i,n) for(int i=0;i<n;i++)
#define forn(i,a,n) for(int i=a;i<n;i++)
#define sz(s) (int)(s.size())
#define pb push_back
#define ford(i,n) for(int i=n-1;i>=0;i--)
#define all(s) s.begin(),s.end()
#define vi vector<int>
#define mod 998244353
using namespace std;
int c,t;
int n,m;
int a[551],b[551],pa[551];
bool f[251][251];
bool dp[251][251][3][2];
int nl[251],nr[251];
// void gtres(){

// }
void solve1(){
    cin>>n>>m;
    rep(i,n)cin>>a[i];
    rep(i,m)cin>>b[i];
    int nb[551];
    rep(i,(1<<n-m)){
        int hd=30,tl=30;
        rep(j,n)
        nb[tl++]=a[j];
        rep(j,n-m){
            if(i&(1<<j)){
                nb[--hd]=(nb[tl-1]^nb[tl-2]);
                tl-=2;
            }else{
                nb[tl++]=(nb[hd]^nb[hd+1]);
                hd+=2;
            }
        }
        bool ok=1;
        rep(j,m)if(nb[hd+j]!=b[j])ok=0;
        if(ok){
            cout<<"Yes\n";
            rep(j,n-m){
                if(i&(1<<j))cout<<2<<" ";else cout<<1<<" ";
            }
            cout<<"\n";
            re;
        }
    }
    cout<<"No\n";
}
vi ans;
void sf(int x,int y,bool ff){
    if(x==1&&y==0)re;
    if(x>=2){
        if(f[x-2][y+1]){
            ans.pb(ff+1);
            sf(x-2,y+1,ff);re;
        }
    }
    if(y>=2){
        if(f[x+1][y-2]){
            ans.pb((1^ff)+1);
            sf(x+1,y-2,ff);re;
        }
    }
}
void solve2(){
    cin>>n>>m;
    rep(i,n)cin>>a[i];
    rep(i,m)cin>>b[i];
    if(m==1){
        int sum=0;
        rep(i,n)sum^=a[i];
        if(sum!=b[0]){
            cout<<"No\n";
            re;
        }
        cout<<"Yes\n";
        rep(i,n-m)cout<<"1 ";
        cout<<"\n";
        re;
    }
    int sum=0;
    rep(i,n)sum^=a[i];
    if(sum!=(b[0]^b[1])){
        cout<<"No\n";
        re;
    }
    forn(i,n,n+n)a[i]=a[i-n];
    rep(i,n)forn(j,i,n){
        int now=0;
        forn(k,i,j+1)now^=a[k];
        if(now!=b[0])continue;
        if(f[n-j-1][i]&&f[j-i+1][0]){
            ans.clear();
            cout<<"Yes\n";
            sf(n-j-1,i,1);sf(j-i+1,0,0);
            rep(i,sz(ans))
            cout<<ans[i]<<" ";
            cout<<"\n";
            re;
        }
        if(f[i][n-j-1]&&f[0][j-i+1]){
            ans.clear();
            cout<<"Yes\n";
            sf(i,n-j-1,0);sf(0,j-i+1,0);
            rep(i,sz(ans))
            cout<<ans[i]<<" ";
            cout<<"\n";
            re;
        }
    }
    rep(i,n){
        forn(j,i,n){
            int now=0;
            forn(k,i,j+1)now^=a[k];
            // if(i==2&&j==3)cout<<now<<" ";
            if(now!=b[1])continue;
            // if(i==2&&j==3){
            //     cout<<f[n-j-1][i]<<" ";
            // }
            if(f[i][n-j-1]&&f[j-i+1][0]){
                ans.clear();
                cout<<"Yes\n";
                sf(i,n-j-1,0);sf(j-i+1,0,0);
                rep(i,sz(ans))
                cout<<ans[i]<<" ";
                cout<<"\n";
                re;
            }
            if(f[n-j-1][i]&&f[0][j-i+1]){
                ans.clear();
                cout<<"Yes\n";
                sf(n-j-1,i,1);sf(0,j-i+1,1);
                rep(i,sz(ans))
                cout<<ans[i]<<" ";
                cout<<"\n";
                re;
            }
        }
    }
    cout<<"No\n";
    re;
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    f[1][0]=1;
    for(int i=2;i<=250;i++){
        for(int j=0;j<=i;j++){
            int k=i-j;
            if(j>=2)
            f[j][k]|=f[j-2][k+1];
            if(k>=2)
            f[j][k]|=f[j+1][k-2];
        }
    }
    cin>>c>>t;
    if(c<=2){
        while(t--)solve1();
        re 0;
    }
    if(c>=3&&c<=6){
        while(t--)solve2();
        re 0;
    }
    bool fff=0;
    if(c>=7&&c<=11)fff=1;
    while(t--){
        cin>>n>>m;
        rep(i,n){
            cin>>a[i+1];
        }
        forn(i,n+1,2*n+1)a[i]=a[i-n];
        rep(i,m)cin>>b[i+1];
        pa[0]=0;
        forn(i,1,2*n+1)pa[i]=pa[i-1]^a[i];
        bool ok=0;
        forn(i,0,n){
            if(fff&&i)continue;
            rep(ia,m+1)rep(ib,n+1)rep(k,3)rep(nf,2)dp[ia][ib][k][nf]=0;
            dp[0][0][0][0]=dp[0][0][0][1]=1;
            forn(ib,1,m+1)forn(ia,1,n+1){
                if(b[ib]==a[ia+i]){
                    if(ia+i<=n)
                    dp[ib][ia][1][0]|=dp[ib-1][ia-1][1][0]|dp[ib-1][ia-1][0][0];
                    else
                    dp[ib][ia][1][1]|=dp[ib-1][ia-1][1][1]|dp[ib-1][ia-1][0][1];
                }
                for(int j=ia-2;j>=0;j--){
                    // if(!((i+j+1>n||i+ia<=n)&&f[ia-j][0]))continue;
                    if(b[ib]!=(pa[ia+i]^pa[i+j]))continue;
                    bool ok1=1,ok2=1,k1=1,k2=1;
                    if(i+j+1<=n&&i+ia>n){
                        int x1=n-i-j,x2=i+ia-n;
                        k1=f[x1][x2];
                        k2=f[x2][x1];
                        if(k1){
                            dp[ib][ia][2][0]|=dp[ib-1][j][2][0]|dp[ib-1][j][1][0];
                        }
                        if(k2)dp[ib][ia][0][1]|=dp[ib-1][j][0][1];
                    }
                    if(i+j+1>n){
                        k1&=f[0][ia-j];
                        k2&=f[ia-j][0];
                        if(k1){
                            dp[ib][ia][2][0]|=dp[ib-1][j][2][0]|dp[ib-1][j][1][0];
                        }
                        if(k2){
                            dp[ib][ia][0][1]|=dp[ib-1][j][0][1];
                            dp[ib][ia][2][1]|=dp[ib-1][j][1][1]|dp[ib-1][j][2][1];
                        }
                    }
                    if(i+ia<=n){
                        k1&=f[ia-j][0];
                        k2&=f[0][ia-j];
                        if(k1){
                            dp[ib][ia][0][0]|=dp[ib-1][j][0][0];
                            dp[ib][ia][2][0]|=dp[ib-1][j][2][0]|dp[ib-1][j][1][0];
                        }
                        if(k2){
                            dp[ib][ia][0][1]|=dp[ib-1][j][0][1];
                        }
                    }
                }
            }
            // if(i==1)
            // cout<<dp[1][2][0][1]<<" ";
            if(dp[m][n][1][0]||dp[m][n][1][1]||dp[m][n][2][0]||dp[m][n][2][1]){
                ok=1;
                // if(dp[m][n][1][0])solve(m,n,1,0,i);
                // else if(dp[m][n][1][1])solve(m,n,1,1,i);
                // else if(dp[m][n][2][0])solve(m,n,2,0,i);
                // else if(dp[m][n][2][1])solve(m,n,2,1,i);
                break;
            }
        }
        if(m*2==n){
            bool no1=1;
            forn(i,1,m+1){
                if(b[i]!=(a[i*2]^a[i*2-1]))no1=0;
            }
            ok|=no1;
        }
        if(ok){
            cout<<"Yes\n";
            rep(i,n-m)cout<<"1 ";
            cout<<"\n";
        }
        
        if(!ok)cout<<"No\n";
    }
    re 0;
}