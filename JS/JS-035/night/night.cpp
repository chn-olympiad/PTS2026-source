#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=255;
int Case,T;
int n,m;
int a[N],b[N];
int sum[N];
bool dp[N][N];
int from[N][N];
vector<int> res[N][N];
bool flag[N][N];
int tot;
void print(int n,int m){
    if(!n)return;
    int p=from[n][m];
    tot+=(int)res[n-p][0].size();
    for(auto x:res[n-p][0]){
        printf("%d ",x);
    }
    print(p,m-1);
}
void solve(){
    scanf("%d %d",&n,&m);
    for(int i=1;i<=n;i++)scanf("%d",&a[i]),sum[i]=sum[i-1]^a[i];
    for(int i=1;i<=m;i++)scanf("%d",&b[i]);
    if(Case<=2){
        for(int msk=0;msk<(1<<n-m);msk++){
            deque<int> q;
            for(int i=1;i<=n;i++)q.push_back(a[i]);
            for(int i=0;i<n-m;i++){
                if(msk&(1<<i)){
                    int x=q.back();q.pop_back();
                    int y=q.back();q.pop_back();
                    q.push_front(x^y);
                }
                else{
                    int x=q.front();q.pop_front();
                    int y=q.front();q.pop_front();
                    q.push_back(x^y);
                }
            }
            bool flag=1;
            for(int i=1;i<=m;i++){
                if(b[i]!=q.front())flag=0;
                else q.pop_front();
            }
            if(flag){
                puts("Yes");
                for(int i=0;i<n-m;i++){
                    printf("%d ",((msk>>i)&1)+1);
                }
                printf("\n");
                return;
            }
        }
        puts("No");
    }
    else if(Case==3){
        int sum=0;
        for(int i=1;i<=n;i++)sum^=a[i];
        if(b[1]==sum){
            puts("No");
            return;
        }
        puts("Yes");
        for(int i=1;i<=n-i;i++)printf("1 ");
        printf("\n");
    }
    else if(Case>=7&&Case<=11){
        tot=0;
        for(int i=1;i<=n;i++)a[i]=a[i+3];
        for(int i=1;i<=m;i++)b[i]=b[i+3];
        n-=3,m-=3;
        memset(dp,0,sizeof(dp));
        memset(from,0,sizeof(from));
        for(int i=1;i<=n;i++)sum[i]=sum[i-1]^a[i];
        dp[0][0]=1;
        flag[0][2]=1;
        for(int i=0;i<=n;i++){
            for(int j=0;j<=n;j++)res[i][j].clear();
        }
        for(int s=0;s<=n;s++){
            for(int x=0;x<=s;x++){
                int y=s-x;
                if(y>=2&&flag[x+1][y-2]){
                    flag[x][y]=1;
                    res[x][y]=res[x+1][y-2];
                    res[x][y].push_back(2);
                }
                else if(x>=2&&flag[x-2][y+1]){
                    flag[x][y]=1;
                    res[x][y]=res[x-2][y+1];
                    res[x][y].push_back(1);
                }
            }
        }
        for(int i=1;i<=n;i++){
            for(int j=0;j<i;j++){
                for(int x=0;x<=m;x++){
                    // cerr<<i<<' '<<j<<' '<<x<<endl;
                    if((flag[i-j][0]||(i==1&&x==0))&&(sum[i]^sum[j])==b[x+1]){
                        dp[i][x+1]|=dp[j][x];
                        if(dp[j][x]){
                            from[i][x+1]=j;
                        }
                    }
                }
            }
        }
        if(dp[n][m]){
            puts("Yes");
            print(n,m);
            // cerr<<(int)res[7][0].size()<<endl;
            for(int i=tot+1;i<=n-m;i++)printf("2 ");
            puts("");
        }
        else{
            puts("No");
        }
    }
    // cerr<<114<<endl;
    return;
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%d %d",&Case,&T);
    while(T--)solve();
    return 0;
}
//g++ -std=c++14 -o a night.cpp
//g++ checker.cpp -o checker -std=gnu++14 -O2 -static
//./checker night1.in night1.out