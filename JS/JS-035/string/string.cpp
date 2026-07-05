#include<bits/stdc++.h>
#define ll long long
using namespace std;
int Case,T;
const int N=205;
char s[N];
int cnt[10005];
int dp[2005][2];
pair<int,int> from[2005][2];
int n,k;
bool check(int msk,int len){
    int ans=0;
    bool flag=0;
    for(int l=0;l<len;l++){
        for(int r=l;r<len;r++){
            if(s[r-l+1]-'0'>((msk>>r)&1)){
                ans+=(len-r);
                break;
            }
            else if(s[r-l+1]-'0'<((msk>>r)&1)){
                break;
            }
            else if(r-l+1==n){
                flag=1;
                break;
            }
            else{
                ans++;
            }
            // cout<<l<<' '<<r<<' '<<ans<<endl;
        }
    }
    
    return ans==k&&flag;
}
string t;
void print(int p=k,int x=1){
    if(!p){
        return;
    }
    print(from[p][x].first,from[p][x].second);
    if(from[p][x].first){
        // printf("1");
        t+="1";
    }
    int lst=from[p][x].first;
    for(int i=dp[lst][from[p][x].second];i<dp[p][x]-1;i++){
        // printf("0");
        t+="0";
    }
    return;
}
bool check1(){
    int len=(int)t.size();
    int ans=0;
    bool flag=0;
    for(int l=0;l<len;l++){
        for(int r=l;r<len;r++){
            // cerr<<l<<' '<<r<<' '<<t[r]<<' '<<s[r-l+1]<<' '<<len<<' '<<n<<endl;
            if(s[r-l+1]>t[r]){
                // cerr<<l<<' '<<r<<endl;
                ans+=(len-r);
                break;
            }
            else if(s[r-l+1]<t[r]){
                // cerr<<l<<' '<<r<<endl;
                break;
            }
            else if(r-l+1==n){
                // cerr<<l<<' '<<r<<endl;
                flag=1;
                break;
            }
            else{
                // cerr<<l<<' '<<r<<endl;
                ans++;
            }
            // cerr<<l<<' '<<r<<' '<<ans<<endl;
        }
    }
    // cerr<<ans<<' '<<n<<' '<<len<<endl;
    return ans==k&&flag;
}
void solve(){
    scanf("%d %d",&n,&k);
    scanf("%s",s+1);
    if(Case<=3){
        // cout<<check(7,6)<<endl;
        for(int len=1;len<=15;len++){
            for(int msk=0;msk<(1<<len);msk++){
                if(check(msk,len)){
                    for(int i=0;i<len;i++){
                        printf("%d",(msk>>i)&1);
                    }
                    printf("\n");
                    return;
                }
            }
        }
        
        puts("Impossible");
    }
    else if(Case<=6){
        t.clear();
        for(int i=1;;i++){
            // if(i>=2000){
            //     cout<<i<<endl;
            // }
            cnt[i]=0;
            for(int j=1;j<=min(i,n-1);j++){
                cnt[i]+=(i-j+1);
            }
            if(cnt[i]>k)break;
        }
        // cerr<<cnt[7]<<endl;
        int inf=1e9;
        dp[0][1]=inf;
        for(int i=1;i<=k;i++)dp[i][0]=dp[i][1]=inf,from[i][0]=from[i][1]={0,0};
        for(int i=1;i<=k;i++){
            for(int j=1;cnt[j]<=i;j++){
                for(int x=0;x<=1;x++){
                    dp[i][x|(j>=n)]=min(dp[i][x|(j>=n)],dp[i-cnt[j]][x]+1+j);
                    if(dp[i][x|(j>=n)]==dp[i-cnt[j]][x]+1+j){
                        from[i][x|(j>=n)]={i-cnt[j],x};
                    }
                }
            }
        }
        
        // cout<<dp[k][1]<<endl;
        if(dp[k][1]==inf){
            puts("Impossible");
            return;
        }
        // cerr<<from[k][1].first<<' '<<from[k][1].second<<' '<<cnt[dp[k][1]-dp[5][0]-1]<<' '<<cnt[dp[5][0]-dp[2][0]-1]<<' '<<dp[5][0]<<' '<<dp[2][0]<<endl;
        print();
        // cerr<<check1()<<endl;
        cout<<t;
        printf("\n");
    }
    return;
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%d %d",&Case,&T);
    while(T--)solve();
    return 0;
}