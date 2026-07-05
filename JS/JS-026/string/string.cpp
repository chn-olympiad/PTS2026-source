#include<bits/stdc++.h>
using namespace std;
#define fr first
#define sc second
#define lowbit(x) (x&(-x))
#define pb push_back
typedef long long ll;
int c,t;
int n,k;
string s;
int a[205],b[205];
void solve1(){
    for(int len=n;len<=15;len++){
        for(int msk=0;msk<(1<<len);msk++){
            for(int i=0;i<len;i++) b[i]=((msk>>i)&1);
            int sum=0;bool ok=0;
            for(int i=0;i<len;i++){
                int o=1;
                for(int j=0;i+j<len;j++){
                    if(o==1){
                        if(j>=n||b[i+j]>a[j]) o=2;
                        if(j<n&&b[i+j]<a[j]) o=0;
                    }
                    if(!o||(o==1&&j<n-1)) sum++;
                    if(j==n-1&&o==1) ok=1;
                }
            }
            if(ok&&sum==k){
                for(int i=0;i<len;i++) cout<<b[i];
                cout<<'\n';
                return;
            }
        }
    }
    cout<<"Impossible"<<'\n';
}
int calc(int x){
    int r=x,l=max(1,x-n+2);
    int sum=(r-l+1)*(l+r)/2;
    return sum;
}
int dp[100005],pre[100005];
void print(int x){
    int l=pre[x];
    if(calc(l)==x){
        while(l--) cout<<0;
        return;
    }
    print(x-calc(l));
    cout<<1;
    while(l--) cout<<0;
}
void solve2(){
    for(int i=0;i<k+2;i++) dp[i]=1e9;
    if(n==1||calc(n)>k){
        cout<<"Impossible"<<'\n';
        return;
    }
    for(int i=n;calc(i)<=k;i++){
        dp[calc(i)]=min(dp[calc(i)],i);
        pre[calc(i)]=i;
    }
    for(int i=0;i<=k;i++){
        if(dp[i]==1e9) continue;
        for(int j=1;j<n&&i+calc(j)<=k;j++){
            if(dp[i+calc(j)]>dp[i]+j+1){
                dp[i+calc(j)]=dp[i]+j+1;
                pre[i+calc(j)]=j;
            }
        }
    }
    if(dp[k]==1e9){
        cout<<"Impossible"<<'\n';
        return;
    }
    print(k);
    cout<<'\n';
}
bool f[205][55][10005];
pair<int,int> lst[205][55][10005];
void print2(int i,int j,int k){
    //cout<<i<<" "<<j<<" "<<k<<endl;
    if(!i&&!j&&!k) return;
    if(!j) cout<<0;
    else cout<<1;
    int nj=lst[i][j][k].fr,nk=lst[i][j][k].sc;
    print2(i-1,nj,nk);
}
void solve3(){
    int tim=0;
    for(int len=n;tim<10;len++){
        if(len*(len+1)/2<=k) continue;
        int tar=len*(len+1)/2-k;
        for(int i=0;i<=len;i++) for(int j=0;j<=n;j++) for(int s=0;s<=tar;s++) f[i][j][s]=0;
        f[0][0][0]=1;
        tim++;
        //cout<<len<<" "<<n<<" "<<tar<<endl;
        for(int i=0;i<len;i++) for(int j=0;j<=n&&j<=i;j++) for(int s=0;s<=tar;s++){
            if(!f[i][j][s]) continue;
            //cout<<i<<" "<<j<<" "<<k<<endl;
            f[i+1][0][s]=1;
            lst[i+1][0][s]={j,s};
            int nj=min(n,j+1);int nk=(s+(nj==n)*(i-n+2));
            f[i+1][nj][nk]=1;
            lst[i+1][nj][nk]={j,s};
        }
        for(int j=0;j<=n;j++) if(f[len][j][tar]){
            print2(len,j,tar);
            cout<<'\n';
            return;
        }
    }
    cout<<"Impossible"<<'\n';
    return;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    while(t--){
        cin>>n>>k;
        cin>>s;
        for(int i=0;i<n;i++) a[i]=s[i]-'0';
        if(c<=3) solve1();
        else if(c<=6) solve2();
        else if(c<=9) solve3();
    }
    return 0;
}