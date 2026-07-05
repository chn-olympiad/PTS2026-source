#include<bits/stdc++.h>
using namespace std;
const int N=55,K=2e3+5,L1=6e2+5,L2=3e2+5;
char c[N];
int id,T,n,k;
namespace solve1{
    int ans;
    char d[N],anss[N];
    bool check(int m){
        int sum=0;
        bool f=0;
        for(int i=1;i<=m;i++){
            for(int j=1;i+j-1<=m;j++){
                if(d[i+j-1]>c[j]) break ;
                if(d[i+j-1]<c[j]){
                    sum+=m-i-j+2;
                    break ;
                }
                if(j==n){
                    f=1;
                    break ;
                }
                sum++;
            }
        }
        return sum==k&&f;
    }
    bool dfs(int x){
        if(check(x-1)){
            if(x<ans){
                for(int i=1;i<x;i++) anss[i]=d[i];
                ans=x-1;
            }
            return 1;
        }
        if(x>15) return 0;
        bool f=0;
        d[x]='0';
        f|=dfs(x+1);
        d[x]='1';
        return f|=dfs(x+1);
    }
    void solve(){
        ans=L1;
        if(!dfs(1)) cout<<"Impossible";
        else for(int i=1;i<=ans;i++) cout<<anss[i];
        cout<<'\n';
    }
}
namespace solve2{
    int lst[L1][K];
    bool f[L1][2][K],g[L1][2][K];
    int sum(int len){
        return len>=n?(2*len-n+2)*(n-1)/2:len*(len+1)/2;
    }
    void Ans(int x,bool y,int z){
        if(!x) return ;
        if(y){
            Ans(x-1,g[x-1][1][z],z);
            cout<<y;
            return ;
        }
        else {
            Ans(x-lst[x][z],1,z-sum(lst[x][z]));
            for(int i=1;i<=lst[x][z];i++) cout<<'0';
        }
    }
    void solve(){
        memset(f,0,sizeof(f));
        memset(g,0,sizeof(g));
        f[0][1][0]=1;
        for(int i=1;i<L1;i++){
            for(int j=0;j<=k;j++){
                f[i][1][j]=f[i-1][1][j]|f[i-1][0][j];
                g[i][1][j]=g[i-1][1][j]|g[i-1][0][j];
                for(int d=1;d<=i&&sum(d)<=j;d++){
                    f[i][0][j]|=f[i-d][1][j-sum(d)];
                    if(f[i-d][1][j-sum(d)]&&(g[i-d][1][j-sum(d)]||d>=n)){
                        g[i][0][j]=1;
                        lst[i][j]=d;
                        break ;
                    }
                }
            }
            if(g[i][0][k]){
                Ans(i,0,k);
                cout<<'\n';
                return ;
            }
        }
        cout<<"Impossible\n";
    }
}
namespace solve3{
    bool f[L2][L2*(L2+10)/2],ans[L2];
    void Ans(int x,int y,const int m){
        if(!x) return ;
        if(f[x-1][y]){
            Ans(x-1,y,m);
            return ;
        }
        int r=m-x+1,l=r-n+1;
        for(int i=l;i<=r;i++) ans[i]=1;
        Ans(x-1,y-x,m);
    }
    void solve(){
        memset(f,0,sizeof(f));
        memset(ans,0,sizeof(ans));
        f[0][0]=1;
        for(int i=1;i<L2;i++){
            int Lim=(i+n)*(i+n-1)/2;
            int lim=i*(i+1)/2;
            for(int j=0;j<=lim;j++)
                f[i][j]=f[i-1][j]|(j>=i?f[i-1][j-i]:0);
            if(Lim>k&&f[i][Lim-k]){
                Ans(i,Lim-k,i+n-1);
                for(int j=1;j<i+n;j++) cout<<ans[j];
                cout<<'\n';
                return ;
            }
        }
        cout<<"Impossible\n";
    }
}
signed main(){
    freopen("string2.in","r",stdin);
    freopen("string2.out","w",stdout);
    cin>>id>>T;
    while(T--){
        scanf("%d%d %s",&n,&k,c+1);
        if(id<=3) solve1::solve();
        else if(id<=6) solve2::solve();
        else solve3::solve();
    }
    return 0;
}
