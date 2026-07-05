#include<bits/stdc++.h>
#define ll long long
#define pb push_back
#define mkp make_pair
#define mxn 200003
#define md 1000000007
#define umap unordered_map
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define rept(i,a,b) for(int i=(a);i<(b);++i)
#define drep(i,a,b) for(int i=(a);i>=(b);--i)
#define pq priority_queue
using namespace std;
inline int read(){
    int x=0;bool fl=0;char c=getchar();
    while(!isdigit(c)){if(c=='-')fl=1;c=getchar();}
    while(isdigit(c))x=(x<<3)+(x<<1)+(c^48),c=getchar();
    return fl?-x:x;
}
int tp,T,n,m,fl,t,f[255],a[255],b[255],d[255];
void dfs(int l,int r){
    if(r-l+1==m){
        rep(i,1,m)if(d[l+i-1]!=b[i])return;
        fl=1;
        puts("Yes");
        rep(i,1,t)cout<<f[i]<<' ';
        cout<<'\n';
        return;
    }
    int v1=d[l-1],v2=d[r+1];
    d[l-1]=d[r-1]^d[r],f[++t]=2;dfs(l-1,r-2);d[l-1]=v1,t--;
    if(fl)return;
    d[r+1]=d[l]^d[l+1],f[++t]=1;dfs(l+2,r+1);d[r+1]=v2,t--;
}
namespace P1{
    bool f[255][255][2];
    int ls[255][255][2];
    void dfs(int x,int y,int b){
        if(x<=3&&y<=3)return;
        // cout<<x<<' '<<y<<' '<<b<<'\n';
        int v=ls[x][y][b],x1=v>>11,y1=(v>>1)&511,b1=v&1;
        if(x1==x-1)return;
        int c=(x-x1+2)/3;
        rept(i,0,c)cout<<2<<' ';
        while(c>2){
            cout<<1<<' ';
            cout<<2<<' ';
            c--;
        }
        dfs(x1,y1,b1);
        cout<<1<<' ';
    }
    void solve1(){
        rep(i,0,n)rep(j,0,m)rept(x,0,2)f[i][j][x]=0;
        f[3][3][0]=1;
        rep(i,1,n)d[i]=d[i-1]^a[i];
        rept(i,3,n){
            rept(j,3,m)rept(x,0,2)if(f[i][j][x]){
                int s=(i<<11)|(j<<1)|x;
                if(!x&&a[i+1]==b[j+1]){
                    f[i+1][j+1][0]=1;
                    ls[i+1][j+1][0]=s;
                }
                for(int k=4;i+k<=n;k+=3)if((d[i+k]^d[i])==b[j+1]){
                    f[i+k][j+1][1]=1;
                    ls[i+k][j+1][1]=s;
                }
            }
        }
        if(f[n][m][0]){
            puts("Yes");
            dfs(n,m,0);
            cout<<'\n';
        }else if(f[n][m][1]){
            puts("Yes");
            dfs(n,m,1);
            cout<<'\n';
        }else{
            puts("No");
        }
    }
}
namespace P2{
    bool f[255][255][2];
    int ls[255][255][2];
    void solve(int x,int y,int b){
        if(x+y<=1)return;
        int c=ls[x][y][b];
        if(c==1){
            cout<<1<<' ';
            solve(x-2,y+1,b);
        }
        if(c==2){
            cout<<2<<' ';
            solve(x+1,y-2,b);
        }
    }
    void solve1(){
        rep(i,1,n)d[i]=d[i-1]^a[i];
        rep(i,0,n)rep(j,0,n)rept(x,0,2)f[i][j][x]=0;
        f[1][0][0]=f[0][1][1]=1;
        rep(s,2,n){
            rep(i,0,s){
                int j=s-i;
                rept(x,0,2)if(i+j){
                    if(i>1&&f[i-2][j+1][x])f[i][j][x]=1,ls[i][j][x]=1;
                    if(j>1&&f[i+1][j-2][x])f[i][j][x]=1,ls[i][j][x]=2;
                }
            }
        }
        rept(i,0,n)rept(j,0,n-i)if(i+j&&(n-i-j)%3){
            int r=(n-i-j)%3,v1=(d[i]^d[n]^d[n-j]),v2=d[n]^v1;
            if(v1==b[1]&&v2==b[2]&&f[i][j][0]&&r==1){
                puts("Yes");
                solve(i,j,0);
                int c1=0,c2=n-i-j;
                while(c1+c2>1){
                    if(c2>1)cout<<2<<' ',c2-=2,c1++;
                    else if(c1>1)cout<<1<<' ',c1-=2,c2++;
                }
                assert(!c1||!c2);
                cout<<'\n';
                return;
            }
            if(v1==b[2]&&v2==b[1]&&f[i][j][0]&&r==2){
                puts("Yes");
                solve(i,j,0);
                int c1=0,c2=n-i-j;
                while(c1+c2>1){
                    if(c2>1)cout<<2<<' ',c2-=2,c1++;
                    else if(c1>1)cout<<1<<' ',c1-=2,c2++;
                }
                assert(!c1||!c2);
                cout<<'\n';
                return;
            }
            if(v1==b[2]&&v2==b[1]&&f[i][j][1]&&r==1){
                puts("Yes");
                solve(i,j,1);
                int c2=0,c1=n-i-j;
                while(c1+c2>1){
                    if(c2>1)cout<<2<<' ',c2-=2,c1++;
                    else if(c1>1)cout<<1<<' ',c1-=2,c2++;
                }
                assert(!c1||!c2);
                cout<<'\n';
                return;
            }
            if(v1==b[1]&&v2==b[2]&&f[i][j][1]&&r==2){
                puts("Yes");
                solve(i,j,1);
                int c2=0,c1=n-i-j;
                while(c1+c2>1){
                    if(c2>1)cout<<2<<' ',c2-=2,c1++;
                    else if(c1>1)cout<<1<<' ',c1-=2,c2++;
                }
                assert(!c1||!c2);
                cout<<'\n';
                return;
            }
        }
        puts("No");
    }
}
void solve(){
    n=read(),m=read();
    rep(i,1,n)a[i]=read();
    rep(i,1,m)b[i]=read();
    if(m==1){
        int s=0;
        rep(i,1,n)s^=a[i];
        if(s==b[1]){
            puts("Yes");
            rept(i,1,n)cout<<1<<' ';
            cout<<'\n';
        }else{
            puts("No");
        }
        return;
    }
    if(n<=16&&m<=16){
        rep(i,1,n)d[i+100]=a[i];
        fl=0,t=0;
        dfs(101,100+n);
        if(!fl)puts("No");
        return;
    }
    bool fl=1;
    if(n<3)fl=0;
    else if(a[1]!=1||a[2]!=1||a[3]!=1)fl=0;
    else{
        rep(i,4,n)if(a[i]&1)fl=0;
    }
    if(m<3)fl=0;
    else if(b[1]!=1||b[2]!=1||b[3]!=1)fl=0;
    else{
        rep(i,4,m)if(b[i]&1)fl=0;
    }
    if(fl){
        P1::solve1();
        return;
    }
    if(m==2){
        P2::solve1();
        return;
    }
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    tp=read(),T=read();
    while(T--)solve();
    return 0;
}