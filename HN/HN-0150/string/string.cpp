#include<bits/stdc++.h>
using namespace std;
const int N=2e3+5,inf=1e9;
int c,t,n,m,num,a[N],dp[N][N],lst[N][N];
string str;
void solve()
{
    if(n==1){
        if(m==0) cout<<"0\n";
        else cout<<"Impossible\n";
        return ;
    }
    int s=0;
    num=0;
    for(int i=1;;i++){
        if(i>=n) s+=n-1;
        else s+=i;
        if(s>m) break;
        a[++num]=s;
    }
    for(int i=0;i<=num;i++){
        for(int j=0;j<=m;j++){
            dp[i][j]=inf;
            lst[i][j]=0;
        }
    }
    if(num<n){
        cout<<"Impossible\n";
        return ;
    }
    dp[1][0]=0;
    for(int i=1;i<=num;i++){
        for(int j=0;j<=m;j++){
            if(j+a[i]<=m&&dp[i][j+a[i]]>dp[i][j]+i+1){
                dp[i][j+a[i]]=dp[i][j]+i+1;
                lst[i][j+a[i]]=1;
            }
            if(dp[i+1][j]>dp[i][j]){
                dp[i+1][j]=dp[i][j];
                lst[i+1][j]=0;
            }
        }
    }
    int mn=inf,p=0;
    for(int i=n;i<=num;i++){
        if(dp[num][m-a[i]]+i+1<mn){
            mn=dp[num][m-a[i]]+i+1;
            p=i;
        }
    }
    if(mn==inf){
        cout<<"Impossible\n";
        return ;
    }
    for(int i=1;i<=p;i++){
        cout<<0;
    }
    int x=num,y=m-a[p];
    while(x!=0){
        if(lst[x][y]==1){
            cout<<1;
            for(int i=1;i<=x;i++) cout<<0;
            y-=a[x];
        }
        else x--;
    }
    cout<<'\n';
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin>>c>>t;
    while(t--){
        cin>>n>>m>>str;
        if(c<=3){
            bool vis=0;
            for(int len=1;len<=15;len++){
                for(int i=0;i<(1<<len);i++){
                    int s=0,cnt=0;
                    for(int j=0;j<len;j++){
                        bool f=0;
                        for(int k=j;k<len;k++){
                            if(f==0&&(k-j+1>n||((i>>k)&1)>str[k-j]-'0')) break;
                            if(k-j+1<=n&&((i>>k)&1)<str[k-j]-'0') f=1;
                            if(f==1||k-j+1!=n) s++;
                            if(f==0&&k-j+1==n) cnt=1;
                        }
                    }
                    if(s==m&&cnt==1){
                        vis=1;
                        for(int j=0;j<len;j++){
                            cout<<((i>>j)&1);
                        }
                        cout<<'\n';
                        break;
                    }
                }
                if(vis==1) break;
            }
            if(vis==0) cout<<"Impossible\n";
        }
        else if(c>=7&&c<=9){
            for(int i=1;i<=n+m/2;i++) cout<<1;
            cout<<'\n';
        }
        else solve();
    }
    return 0;
}
