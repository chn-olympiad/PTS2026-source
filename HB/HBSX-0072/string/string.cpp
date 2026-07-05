#include<bits/stdc++.h>
#define ll long long
using namespace std;
ll c,n,k,sum1;
string s;
inline void solve1(){
    string c="",ans1="";
    ll ans=1000;
    for(int len=s.size();len<=15;len++){
        for(int i=0;i<(1<<len);i++){
            c="";for(int j=0;j<len;j++){if((1<<j)&i)c+="1";else c+="0";}
            if(c.find(s)>=100000)continue;
            ll sum=0;
            for(int l=0;l<len;l++){
                string a="";
                for(int r=l;r<len;r++){
                    a+=c[r];
                    if(a<s)sum++;
                }
            }if(sum==k){ans1=c;ans=len;break;}
        }if(ans!=1000)break;
    }
    if(ans!=1000)cout<<ans1<<"\n";
    else cout<<"Impossible\n";
}
ll dp[3005],fr[3005];
inline void solve2(){
    memset(dp,0x3f,sizeof(dp));
    memset(fr,0,sizeof(fr));
    dp[sum1]=0;fr[sum1]=-1;
    for(int i=1;i<n;i++){
        ll w=i*(i+1)/2,v=i+1;
        for(int j=sum1+1;j<=k;j++){
            if(dp[j-w]+v<=dp[j])fr[j]=v,dp[j]=dp[j-w]+v;
        }
    }ll w=n-1,v=1;
    for(int j=sum1+1;j<=k;j++){
        if(dp[j-w]+v<=dp[j])fr[j]=114514,dp[j]=dp[j-w]+v;
    }
    if(dp[k]==dp[0]){cout<<"Impossible\n";return ;}
    ll now=k,cnt=0;
    while(fr[now]!=-1){
        if(fr[now]==114514){
            cnt++;now-=w;continue;
        }if(fr[now]==-1)break;
        ll p=fr[now]*(fr[now]-1)/2;
        for(int i=1;i<fr[now];i++)cout<<0;
        cout<<1;
        now-=p;
    }cout<<s;
    for(int i=1;i<=cnt;i++)cout<<0;cout<<"\n";
    return ;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int T;cin>>c>>T;
    while(T--){
        cin>>n>>k>>s;sum1=0;
        for(int l=0;l<n;l++){
            string a="";
            for(int r=l;r<n;r++){
                a+=s[r];
                if(a<s)sum1++;
            }
        }if(sum1>k){cout<<"Impossible\n";continue;}
        if(c<=3){
            solve1();
        }else if(c<=6){
            solve2();
        }else {cout<<"Impossible\n";continue;}
    }
    return 0;
}