#include<bits/stdc++.h>
using namespace std;
int c,T,n,K,cur[205],s[205],dp[2005][1005];
pair<int,int> from[2005][1005];
string S;
int check(int len){
    int cnt=0,flg=0,flgg=0;
    for(int i=1;i<=len;i++){
        flg=0;
        for(int j=i,k=1;j<=len;j++,k++){
            if(!flg&&s[k]<cur[j]) flg=1;
            if(!flg&&s[k]>cur[j]) flg=2;
            if(flg!=1) cnt++;
            if(!flg&&k==n){flgg=1,cnt--;break;}
            else if(k==n) k--;
        }
    }
    if(flgg) return cnt;
    else return -1;
}
int get(int len){
    int ret=0;
    for(int i=1;i<=len;i++) ret+=(cur[i]<<(i-1));
    return ret;
}
pair<int,int> dfs(int len){
    if(len>15) return {1e9,0};
    if(check(len)==K) return {len,get(len)};
    cur[++len]=0;pair<int,int> ret1=dfs(len);
    cur[len]=1;pair<int,int> ret2=dfs(len);
    if(ret1>ret2) return ret2;
    else return ret1;
}
int F(int x,int y){
    if(x<=y) return x*(x-1)/2;
    else return (2*x-y+1)*(y-1)/2;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>T;
    if(c<=3){
        while(T--){
            cin>>n>>K;cin>>S;
            for(int i=1;i<=n;i++) s[i]=S[i-1]-'0';
            pair<int,int> ans=dfs(0);
            if(ans.first>=15) cout<<"Impossible";
            else for(int i=0;i<ans.first;i++) if(ans.second&(1<<i)) cout<<1;else cout<<0;
            cout<<endl;
        }
    }
    else if(c<=6){
        while(T--){
            cin>>n>>K;cin>>S;
            for(int i=1;i<=n;i++) s[i]=S[i-1]-'0';
            for(int i=0;i<=K;i++) for(int j=0;j<=100;j++) dp[i][j]=1e9;dp[0][0]=0,dp[0][1]=1;
            for(int i=1;i<=K;i++){
                for(int j=1;F(j,n)<=i;j++){
                    for(int k=1;k<=100;k++){
                        if(dp[i][max(k,j-1)]>dp[i-F(j,n)][k]+j){
                            dp[i][max(k,j-1)]=dp[i-F(j,n)][k]+j;
                            from[i][max(k,j-1)]={j,k};
                        }
                        
                    }
                }
            }
            int ans=1e9;
            for(int i=n;i<=100;i++) ans=min(ans,dp[K][i]);
            if(ans>=1e8) cout<<"Impossible"<<endl;
            else{
                for(int i=n;i<=100;i++){
                    if(dp[K][i]==ans){
                        int p1=K,p2=i;
                        while(p1!=0&&p2!=0){
                            for(int i=1;i<from[p1][p2].first;i++) cout<<0;
                            int kk=from[p1][p2].second;
                            p1-=F(from[p1][p2].first,n);
                            p2=kk;
                            if(p1!=0) cout<<1;
                        }
                        cout<<endl;
                        break;
                    }
                }
            }
        }
    }
}