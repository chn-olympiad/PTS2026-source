#include<bits/stdc++.h>
#define int long long
#define N 1000005
#define INF 1e18
using namespace std;
string s;
int c,T,n,k,a[N],b[N],cnt,tmp;
int dp[N],v[N],w[N],lst[N],mi,tot,mtot,mk;
bool check1(){
    for(int i=1,qwq;i<=cnt;i++){
        if(cnt-i+1<n) return 0;
        qwq=0;
        for(int j=i,k=1;j<=i+n-1;j++,k++){
            if(a[k]==b[j]) qwq++;
        }
        if(qwq==n) return 1;
    }
    return 0;
}
bool check2(){
    int tot=0;
    for(int l=1;l<=cnt;l++){
        for(int r=l;r<=cnt;r++){
            for(int k=l,fnt=1;k<=r&&fnt<=n;k++,fnt++){
                if(b[k]>a[fnt]){ tot--; break; }
                if(b[k]<a[fnt]) break;
                if(fnt==n) tot--;
            }
            tot++;
        }
    }
    return tot==k;
}
void solve1(){
    for(int i=1;i<=15;i++){
        for(int j=0;j<(1<<i);j++){
            cnt=0,tmp=j;
            while(cnt<i) b[++cnt]=tmp%2,tmp/=2;
            if(check1()&&check2()){
                for(int l=1;l<=cnt;l++) cout<<b[l];
                cout<<'\n'; return;
            }
        }
    }
    cout<<"Impossible"<<'\n';
}
void solve2(){
    k-=n*(n+1)/2-1,tot=0,mi=INF;
    if(k<0){
        cout<<"Impossible"<<'\n';
        return;
    }
    for(int i=1;i<=k;i++) dp[i]=INF;
    for(int i=1;i<=n-1;i++) v[i]=i*(i+1)/2,w[i]=i+1;
    for(int i=1;i<=n-1;i++){
        for(int j=k;j>=v[i];j--){
            if(dp[j-v[i]]+w[i]<dp[j])
            dp[j]=dp[j-v[i]]+w[i],lst[j]=i;
        }
    }
    while(k>=0){
        tmp=tot+dp[k];
        if(tmp<mi) mi=tmp,mtot=tot,mk=k;
        tot++,k-=n-1;
    }
    for(int i=1;i<=n+mtot;i++) cout<<0;
    while(mk){
        cout<<1;
        for(int i=1;i<=lst[mk];i++) cout<<0;
        mk-=v[lst[mk]];
    }
    cout<<'\n';
}
signed main(){
    ios::sync_with_stdio(false);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>T;
    while(T--){
        cin>>n>>k>>s,s=" "+s;
        for(int i=1;i<=n;i++) a[i]=s[i]-'0';
        if(c<=3) solve1();
        else solve2();
    }
    return 0;
}