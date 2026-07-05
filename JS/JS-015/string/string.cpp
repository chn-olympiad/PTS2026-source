#include<bits/stdc++.h>
#define re return
// #define int long long
#define rep(i,n) for(int i=0;i<n;i++)
#define forn(i,a,n) for(int i=a;i<n;i++)
#define sz(s) (int)(s.size())
#define pb push_back
#define ford(i,n) for(int i=n-1;i>=0;i--)
#define all(s) s.begin(),s.end()
#define vi vector<int>
#define mod 998244353
#define B 91
using namespace std;
int c,tt;
string s;
int n,k;
int dp[3005][91][205],pr1[3005][91][205],pr2[3005][91][205];
int cnt[210][2],to[210][2],c2[210][2];
int a[210];
int bb[210],siz;
const int B1=91*205;
void solve(int x,int y,int z,bool f){
    // cout<<x<<" "<<y<<" "<<z<<" "<<f<<"\n";
    if(f){
        if(pr1[x][y][z]==-1)re;
        int np=pr1[x][y][z];
        int nc=np%2;np/=2;
        z=np%205;
        np/=205;
        y=np%91;
        np/=91;
        x=np;
        solve(x,y,z,f);
        bb[siz++]=nc;
        cout<<nc;
        re;
    }
    if(pr2[x][y][z]==-1){
        solve(x,y,z,1);re;
    }
        int np=pr2[x][y][z];
        int nc=np%2;np/=2;
        z=np%205;
        np/=205;
        y=np%91;
        np/=91;
        x=np;
        solve(x,y,z,f);
        bb[siz++]=nc;
        cout<<nc;
        re;
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>tt;
    while(tt--){
        cin>>n>>k>>s;
        rep(i,n)a[i]=s[i]-'0';
        if(n==1&&a[0]==0){
            cout<<"Impossible\n";
            continue;
        }
        rep(i,n+1){
            rep(c,2){
                to[i][c]=cnt[i][c]=c2[i][c]=0;
                rep(j,min(n,i+1)){
                    bool ok=1;
                    rep(ii,j){
                        if(a[ii]!=a[i-j+ii])ok=0;
                    }
                    if(!ok)continue;
                    if(a[j]==c){
                        to[i][c]=j+1;
                        if(j+1<n)
                        c2[i][c]++;
                    }
                    if(a[j]>c)
                    cnt[i][c]++,c2[i][c]++;
                }
            }
        }
        memset(pr1,-1,sizeof(pr1));
        memset(dp,0x3f,sizeof(dp));
        dp[0][0][0]=0;
        rep(now,k){
            rep(i,B){
                ford(j,n+1){
                    if(dp[now][i][j]>1e9)continue;
                    rep(c,2){
                        int nn=now+i+c2[j][c],ni=i+cnt[j][c],nj=to[j][c];
                        if(nn>k||ni>=B)continue;
                        if(dp[nn][ni][nj]>dp[now][i][j]+1){
                            dp[nn][ni][nj]=dp[now][i][j]+1;
                            pr1[nn][ni][nj]=(now*B1+i*205+j)*2+c;
                        }
                    }
                    
                }
                rep(j,2){
                    if(dp[now][i][j]>1e9)continue;
                    rep(c,2){
                        int nn=now+i+c2[j][c],ni=i+cnt[j][c],nj=to[j][c];
                        if(nn>k||ni>=B)continue;
                        if(dp[nn][ni][nj]>dp[now][i][j]+1){
                            dp[nn][ni][nj]=dp[now][i][j]+1;
                            pr1[nn][ni][nj]=(now*B1+i*205+j)*2+c;
                        }
                    }
                }    
            }
        }
        // cout<<dp[k][0][1]<<"\n";
        // cout<<dp[0][0][1]<<"\n";
        siz=0;
        memset(pr2,-1,sizeof(pr2));
        rep(now,k+1)
        rep(i,B)
        rep(j,n)
        dp[now][i][j]=1e9+1;
        rep(now,k){
            rep(i,B){
                ford(j,n+1){
                    if(dp[now][i][j]>1e9)continue;
                    rep(c,2){
                        // if(now==0&&i==0&&j==1&&c==0){
                        //     cout<<c2[j][c]<<" "<<cnt[j][c]<<"\n";
                        // }
                        int nn=now+i+c2[j][c],ni=i+cnt[j][c],nj=to[j][c];
                        if(nn>k||ni>=B)continue;
                        if(dp[nn][ni][nj]>dp[now][i][j]+1){
                            dp[nn][ni][nj]=dp[now][i][j]+1;
                            pr2[nn][ni][nj]=(now*B1+i*205+j)*2+c;
                        }
                    }
                    
                }
                rep(j,2){
                    if(dp[now][i][j]>1e9)continue;
                    rep(c,2){
                        int nn=now+i+c2[j][c],ni=i+cnt[j][c],nj=to[j][c];
                        if(nn>k||ni>=B)continue;
                        if(dp[nn][ni][nj]>dp[now][i][j]+1){
                            dp[nn][ni][nj]=dp[now][i][j]+1;
                            pr2[nn][ni][nj]=(now*B1+i*205+j)*2+c;
                        }
                    }
                }    
            }
        }
        int ans=1e9+1;
        int nk,ni,nj;
        rep(i,B)rep(j,n+1){
            ans=min(ans,dp[k][i][j]);
            if(ans==dp[k][i][j])
            nk=k,ni=i,nj=j;
        }
        // cout<<nk<<" "<<ni<<" "<<nj<<"\n";
        if(ans<=10000)
        solve(nk,ni,nj,0);
        else
        cout<<"Impossible";
        cout<<"\n";
    }
    re 0;
}
/*
dp[k][i][j]   --c--> dp[k+i+c2[j][c]][i+cnt[j][c]][to[j][c]]
*/