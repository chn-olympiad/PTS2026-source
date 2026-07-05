#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=220;
int n,m,s[N],t[N];
int H;
bool check(int len,int S,int H){
    for(int x=0;x<=len-n;++x){
        int T=((S>>x)^H);
        if(((T>>n)<<n)==T)return 1;
    }
    return 0;
}
bool cmp(int l,int r){
    for(int i=l;i<=min(r,l+n-1);++i){
        if(t[i]>s[i-l+1])return 0;
        if(t[i]<s[i-l+1])return 1;
    }
    return (r-l+1<n);
}
int cntST(int len){
    int cnt=0;
    for(int l=1;l<=len;++l){
        for(int r=l;r<=len;++r){
            if(cmp(l,r))++cnt;
        }
    }
    return cnt;
}
bool work(int len){
    for(int S=0;S<(1<<len);++S){
        if(!check(len,S,H))continue;
        for(int i=1;i<=len;++i)t[len-i+1]=((S>>(i-1))&1);
        if(cntST(len)==m){
            for(int i=1;i<=len;++i)cout<<t[i];
            cout<<'\n';
            return 1;
        }
    }
    return 0;
}
void solve0(){
    int len=n*(n+1)/2-1;
    if(m<len){
        cout<<"Impossible\n";
        return;
    }
    for(int i=1;i<=n;++i)cout<<s[i];
    for(int i=1;i<=(m-len)/(n-1);++i)cout<<0;
    int res=(m-len)%(n-1);
    for(int i=res;i;--i)if(i*(i+1)/2<=res){
        while(res-(i*(i+1)/2)>=0){
            res-=(i*(i+1)/2);
            cout<<1;
            for(int x=1;x<=i;++x)cout<<0;
        }
    }
    cout<<'\n';
}
void solve(){
    cin>>n>>m;
    H=0;
    for(int i=1;i<=n;++i){
        char ch;cin>>ch;
        s[i]=ch-'0';
        H=((H<<1)|s[i]);
    }
    
    for(int len=n;len<=15;++len){
        if(work(len))return ;
    }
    if(!H && n>=2){
        solve0();
        return;
    }
    cout<<"Impossible\n";
    return;
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);cin.tie(0),cout.tie(0);
    int C,T;cin>>C>>T;
    while(T--)solve();
    return 0;
}