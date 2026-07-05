#include<bits/stdc++.h>
using namespace std;
const int N=200+5;
const int K=2000+5;
const int M=15+2;
int c,t,m;
int n,k;
int a[N],vis[M],flagans;
int ans[M];
void dfs(int now){
    if(now==m+1){
        int flag=0;
        for(int i=1;i<=m;i++){
            int now=1;
            for(int j=i;j<=m;j++){
                if(a[now]==vis[j]){
                    now++;
                    if(now==n+1){
                        flag=1;
                        break;
                    }
                }
                else    break;
            }
        }
        if(flag==0) return;
        int tott=0;
        for(int i=1;i<=m;i++){
            int flagg=0,now=1,tot=0;
            for(int j=i;j<=m;j++){
                if(a[now]>vis[j]){
                    flagg=1;
                }
                else if(a[now]<vis[j] && flagg==0){
                    break;
                }
                now++;
                if(flagg==1 || now<=n){
                    tot++;
                }
            }
            tott+=tot;
        }
        /*if(m==4 && vis[1]==0 && vis[2]==1 && vis[3]==0 && vis[4]==1){
            cout<<"#"<<" "<<tott<<"\n";
        }*/
        if(tott!=k) return;
        flagans=1;
        for(int i=1;i<=m;i++){
            ans[i]=vis[i];
        }
        return;
    }
    for(int i=0;i<=1;i++){
        vis[now]=i;
        dfs(now+1);
        vis[now]=0;
    }
}
long long sum[K];
long long f[K][K],minn[K];
int pre[K];
int dp[K],minn2[K];
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    f[0][0]=1;
    for(int i=1;i<=2000;i++){
        f[i][0]=1;
        for(int j=1;j<=i;j++){
            f[i][j]=f[i-1][j]+f[i-1][j-1];
            if(f[i][j]>2000)    f[i][j]=-1;
            if(f[i-1][j]==-1 || f[i-1][j-1]==-1)    f[i][j]=-1;
        }
    }
    while(t--){
        cin>>n>>k;
        char c;
        int flag1=1,flag2=1;
        for(int i=1;i<=n;i++){
            cin>>c;
            a[i]=c-'0';
            if(a[i]==0) flag2=0;
            else    flag1=0;
        }
        if(flag1==1){
            for(int i=1;i<=k;i++){
                for(int j=1;j<=min(n-1,i);j++){
                    sum[i]+=i-j+1;
                    if(sum[i]>k){
                        sum[i]=-1;
                        break;
                    }
                }
                if(sum[i]!=-1 && minn[sum[i]]==0){
                    minn[sum[i]]=i;
                }
                if(sum[i]!=-1 && minn2[sum[i]]==0 && i>=n){
                    minn2[sum[i]]=i;
                }
            }
            //cout<<sum[334]<<" "<<sum[4]<<" "<<sum[1]<<"\n";
           for(int i=1;i<=k;i++){
                dp[i]=1e9;
                //cout<<"#"<<" "<<t<<endl;
            }
            //cout<<minn[1]<<"\n";
            for(int i=1;i<=k;i++){
                for(int j=1;j<i;j++){
                    if(minn[i-j]!=0 && dp[j]!=0 && dp[j]+minn[i-j]+1<dp[i] && (j!=0 || minn[i-j]>=n)){
                        dp[i]=dp[j]+minn[i-j]+1;
                        pre[i]=j;
                    }
                }
                if(minn2[i]!=0 && minn2[i]+1<dp[i]){
                    dp[i]=minn2[i]+1;
                    pre[i]=0;
                }
                /*if(i==1989){
                    cout<<dp[i]<<" "<<pre[i]<<"\n";
                }
                if(i==1999){
                    cout<<dp[i]<<" "<<pre[i]<<"\n";
                }
                if(i==2000){
                    cout<<dp[i]<<" "<<pre[i]<<"\n";
                }*/
            }
            if(dp[k]==1e9){
                cout<<"Impossible"<<"\n";
            }
            else{
                //cout<<"possible"<<"\n";
                //continue;
                int now=k;
                while(now!=0){
                    //cout<<now<<endl;
                    //cout<<"#"<<" "<<minn[now-pre[now]]<<endl;
                    for(int i=1;i<=minn[now-pre[now]];i++){
                        cout<<"0";
                    }
                    now=pre[now];
                    if(now!=0)  cout<<"1";
                }
                cout<<"\n";
            }
            //return 0;
            for(int i=1;i<=n;i++){
                a[i]=0;
            }
            for(int i=1;i<=k;i++){
                minn[i]=0;
                sum[i]=0;
                minn2[i]=0;
            }
            continue;
        }
        for(int i=1;i<=15;i++){
            m=i;
            dfs(1);
            if(flagans){
                for(int j=1;j<=m;j++){
                    cout<<ans[j];
                }
                cout<<"\n";
                break;
            }
        }
        for(int i=1;i<=n;i++){
            a[i]=0;
        }
        for(int i=1;i<=m;i++){
            vis[i]=ans[i]=0;
        }
        if(!flagans){
            cout<<"Impossible"<<"\n";
            continue;
        }
        flagans=0;
    }
    return 0;
}
