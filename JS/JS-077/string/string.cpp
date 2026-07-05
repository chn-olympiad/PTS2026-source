#include<bits/stdc++.h>
#define file(x,y) freopen(#x".in","r",stdin),freopen(#y".out","w",stdout)
using namespace std;
namespace Sub123{
bool check(string s,string t,int k){
    int cnt=0;
    bool bl=0;
    for(int l=0;l<t.size();l++)for(int len=1;l+len-1<t.size();len++){
        string sub=t.substr(l,len);
        if(sub==s)bl=1;
        else if(sub<s){
            cnt++;
            if(cnt>k)return 0;
        }
    }
    if(bl&&cnt==k)return 1;
    else return 0;
}
void solve(){
    int n,m;
    string s;
    cin>>n>>m>>s;
    for(int k=1;k<=15;k++){
        for(int msk=0;msk<(1<<k);msk++){
            string t;
            for(int i=0;i<k;i++)t+=((msk>>i)&1)+'0';
            if(check(s,t,m)){
                cout<<t<<endl;
                return;
            }
        }
    }
    cout<<"Impossible\n";
}
}
namespace Sub456{
void solve(){
    int n,m;
    string s;
    cin>>n>>m>>s;
    vector<int>c,w;
    c.push_back(1);
    w.push_back(n-1);
    for(int i=2;i<=n;i++)c.push_back(i),w.push_back(i*(i-1)/2);
    m-=(n+1)*n/2-1;
    if(m<0){
        cout<<"Impossible\n";
        return;
    }
    vector<int>dp(m+1,1e9);
    dp[0]=0;
    for(int i=1;i<=m;i++)for(int j=0;j<n;j++){
        if(i>=w[j])dp[i]=min(dp[i],dp[i-w[j]]+c[j]);
    }
    vector<int>cnt(n),lst(m+1);
    for(int i=1;i<=m;i++)for(int j=0;j<n;j++)if(i>=w[j])if(dp[i]==dp[i-w[j]]+c[j]){
        lst[i]=j;
    }
    int now=m;
    while(now){
        int i=lst[now];
        cnt[i]++;
        now=now-w[i];
    }
    cout<<s;
    for(int i=0;i<n;i++){
        if(i==0)for(int j=0;j<cnt[i];j++)cout<<0;
        else{
            string t="1"+string(c[i]-1,'0');
            for(int j=0;j<cnt[i];j++)cout<<t;
        }
    }
    cout<<endl;
}
}
int main(){
    file(string,string);
    int c,t;
    cin>>c>>t;
    while(t--){
        if(c<=3)Sub123::solve();
        else if(c<=6)Sub456::solve();
    }
}