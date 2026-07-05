#include<bits/stdc++.h>
using namespace std;
#define int long long
int c,t;
int n,k,sum;
string s;
int w[100005],v[100005];
int dp[100005];
int pre[100005];
int cnt[100005];
int check(int x,int y){
    if(x<y)return x*(x+1)/2;
    else return y*(y+1)/2+(x-y)*y;
}
int work(int x){
    for(int i=1;i<=x;i++){
        dp[i]=1e18;
        for(int j=1;j<=2000;j++){
            if(w[j]>i)break;
            if(dp[i-w[j]]+v[j]<dp[i]){
                dp[i]=dp[i-w[j]]+v[j];
                pre[i]=i-w[j];
                cnt[i]=v[j];
            }
        }
    }return dp[x];
}
void print(int x){
    if(x==0)return;
    cout<<1;
    for(int i=1;i<cnt[x];i++)cout<<0;
    print(pre[x]);
}
int checkc(string t,string s){
    if(t.find(s)==t.npos)return -1;
    int cnt=0;
    for(int i=0;i<t.size();i++){
        string tt;
        for(int j=i;j<t.size();j++){
            tt.push_back(t[j]);
            cnt+=(tt<s);
        }
    }return cnt;
}
void bfs(){
    queue<string> q;
    q.push("");
    while(!q.empty()){
        string t=q.front();
        q.pop();
        if(checkc(t,s)==k){
            cout<<t<<"\n";
            return;
        }if(t.size()<15){
            q.push(t+"0"),q.push(t+"1");
        }
    }cout<<"Impossible\n";
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    while(t--){
        cin>>n>>k;
        cin>>s;
        if(4<=c&&c<=6){
            for(int i=1;i<=2000;i++)w[i]=check(i,n-1),v[i]=i+1;
            if(check(n,n-1)>k){
                cout<<"Impossible\n";
                continue;
            }
            int ans=0,mini=1e18;
            for(int i=n;check(i,n-1)<=k;i++){
                int sum=i+work(k-check(i,n-1));
                if(sum<mini){
                    mini=sum;
                    ans=i;
                }
            }
            work(ans);
            for(int i=1;i<=ans;i++)cout<<"0";
            print(k-check(ans,n-1));
            cout<<"\n";
        }else{
            bfs();
        }
    }
    return 0;
}
/*
zrr是个天才,尤其在字符串理论方面有着异于常人的天赋。为了赞颂她的才华,
人们常常将那些满足特定优美性质的字符串命名为“zrr串”。
*/