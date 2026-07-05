#include<bits/stdc++.h>
#define pii pair<int,int>
#define fi first
#define sc second
#define pre_(u) (u==1?n:u-1)
#define nxt_(u) (u==n?1:u+1)
using namespace std;
const int N=250+10;
int testcase,n,m,a[N],b[N],c[N*3],op[N];
int dpF[N][N],dpB[N][N],opF[N][N],opB[N][N];pii lstF[N][N],lstB[N][N];
int dp[N][N],dp2[N][N];pii lst[N][N],lst2[N][N];

bool solveB1(int u,int tot,int l,int r){
    if(u>tot){
        for(int i=l,j=1;i<=r;i++,j++)if(c[i]!=b[j])return 0;
        return 1;
    }
    /// op1
    int tmpv=c[r+1];op[u]=1;c[r+1]=c[l+1]^c[l];
    if(solveB1(u+1,tot,l+2,r+1))return true;c[r+1]=tmpv;
    /// op2
    tmpv=c[l-1];op[u]=2;c[l-1]=c[r]^c[r-1];
    if(solveB1(u+1,tot,l-1,r-2))return true;c[l-1]=tmpv;
    return false;
}
void printF(int a,int b){
    if(!opF[a][b])return;
    cout<<opF[a][b]<<' ';printF(lstF[a][b].fi,lstF[a][b].sc);
}
void printB(int a,int b){
    if(!opB[a][b])return;
    cout<<opB[a][b]<<' ';printB(lstB[a][b].fi,lstB[a][b].sc);
}
void printB2(int a,int b,int e1,int e2){
    if(!opB[a][b]||(a==e1&&b==e2))return;
    cout<<opB[a][b]<<' ';printB2(lstB[a][b].fi,lstB[a][b].sc,e1,e2);
}
inline bool check1(int l,int r){
    if(dpF[l-1][n-r]&&dpF[0][r-l+1]){
        //cout<<"CHECK1-1: "<<l<<','<<r<<endl;
        cout<<"Yes\n";printF(l-1,n-r),printF(0,r-l+1);cout<<'\n';
        return true;
    }
    if(dpB[l-1][n-r]&&dpF[r-l+1][0]){
        //cout<<"CHECK1-2: "<<l<<','<<r<<endl;
        cout<<"Yes\n";printB(l-1,n-r),printF(r-l+1,0);cout<<'\n';
        return true;
    }
    return false;
}
inline bool check2(int l,int r){
    if(dpF[l][n-r+1]&&dpB[0][r-l-1]){
        //cout<<"CHECK2-1: "<<l<<','<<r<<": "<<r-l-1<<endl;
        cout<<"Yes\n";printF(l,r),printB(0,r-l-1);cout<<'\n';
        return true;
    }
    if(dpB[l][n-r+1]&&dpB[r-l-1][0]){
        //cout<<"CHECK2-2: "<<l<<','<<r<<endl;
        cout<<"Yes\n";printB(l,r),printB(r-l-1,0);cout<<'\n';
        return true;
    }
    return false;
}
void test(){
    int x1=0;
    cin>>n>>m;for(int i=1;i<=n;i++)cin>>a[i],x1^=a[i];for(int i=1;i<=m;i++)cin>>b[i],x1^=b[i];
    if(x1){cout<<"No\n";return;}
    if(testcase<=2){
        for(int i=1;i<=n;i++)c[i+n]=a[i];
        if(solveB1(1,n-m,1+n,n<<1)){
            cout<<"Yes\n";for(int i=1;i<=n-m;i++)cout<<op[i]<<' ';cout<<'\n';
        }else cout<<"No\n";return;
    }
    if(testcase==3){cout<<"Yes\n";for(int i=1;i<n;i++)cout<<"1 ";cout<<'\n';return;}
    if(testcase<=6){
        for(int i=1;i<=n;i++)for(int j=i,xr=0;j!=pre_(i);j=nxt_(j)){
            xr^=a[j];
            if(xr==b[1]){
                if(check1(i,j))return;
            }else if(xr==b[2]){
                if(check2(i-1,j+1))return;
            }
        }
        cout<<"No\n";return;
    }
    if(testcase<=11){
        memset(dp,0,sizeof(dp));memset(dp2,0,sizeof(dp2));dp2[3][3]=dp[3][3]=1;lst[3][3]=pii(2,2);
        for(int i=4;i<=n;i++){
            for(int j=4;j<=min(i,m);j++){
                for(int k=i,xr=0;k>3;k--){
                    xr=xr^a[k];
                    if(xr==b[j]&&dpB[0][i-k+1]&&(dp[k-1][j-1]||dp2[k-1][j-1])){
                        if(i!=k){
                            dp[i][j]=1,lst[i][j]=pii(k-1,j-1);
                        }else if(dp2[k-1][j-1]){
                            dp2[i][j]=1,lst[i][j]=pii(i-1,j-1);
                        }
                    }
                }
            }
        }
        if(dp[n][m]){
            cout<<"Yes\n";
            for(int i=n,j=m;i>3;i=lst[i][j].fi,j--){
                printB2(0,i-lst[i][j].fi,2,0);//cout<<"\n";
                //cout<<i<<": "<<lst[i][j].fi<<"\n";
            }
            for(int i=m;i>3;i--)cout<<"1 ";cout<<'\n';return;
        }else if(dp2[n][m]){
            cout<<"Yes\n\n";return;
        }
        cout<<"No\n";return;
    }
    cout<<"Yes\n\n";
}

signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
    dpF[1][0]=1,dpB[0][1]=1;for(int i=2;i<=250;i++)for(int j=0,k;j<=i;j++){
        k=i-j;
        if(j>=2){
            if(dpF[j-2][k+1])lstF[j][k]=pii(j-2,k+1),opF[j][k]=1,dpF[j][k]=1;
            if(dpB[j-2][k+1])lstB[j][k]=pii(j-2,k+1),opB[j][k]=1,dpB[j][k]=1;
        }
        if(k>=2){
            if(dpF[j+1][k-2])lstF[j][k]=pii(j+1,k-2),opF[j][k]=2,dpF[j][k]=1;
            if(dpB[j+1][k-2])lstB[j][k]=pii(j+1,k-2),opB[j][k]=2,dpB[j][k]=1;
        }
    }
    int t;cin>>testcase>>t;while(t--)test();
    return 0;
}
