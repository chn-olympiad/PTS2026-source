#include<bits/stdc++.h>
#define N 201
#define K 3001
#define INF 1e18
using namespace std;
typedef long long ll;
ll n,k,len=K,f[N][K],jc[N][K],v[N],w[N];
char ans[2*K],ans2[2*K];
string ch;
void dfs(ll x,ll c){
    if(x-1>=len) return;
    if(c>k) return;
    if(c==k){
        bool flag=0;
        for(ll i=x-1;i>=1;i--){
            ll j=1;
            for(ll k=i;k>=1&&j<ch.size();k--,j++)
                if(ans[k]!=ch[j]) break;
            if(j==ch.size()){
                flag=1;
                break;
            }
        }
        if(flag){
            for(ll i=x-1;i>=1;i--) ans2[x-i]=ans[i];
            len=x-1;
            return;
        }
    }
    if(x==16) return;
    ans[x]='0';
    ll nc=c;
    for(ll i=x,j=1;i>=1&&j<ch.size();i--,j++){
        if(ans[i]<ch[j]){
            nc+=i;
            break;
        }
        if(ans[i]>ch[j]) break;
        if(j!=ch.size()-1) nc++;
    }
    // printf("%lld 0 %lld\n",x,nc);
    dfs(x+1,nc);
    // printf("ed %lld\n",x);
    ans[x]='1';
    nc=c;
    for(ll i=x,j=1;i>=1&&j<ch.size();i--,j++){
        if(ans[i]<ch[j]){
            nc+=i;
            break;
        }
        if(ans[i]>ch[j]) break;
        if(j!=ch.size()-1) nc++;
    }
    // printf("%lld 1 %lld\n",x,nc);
    dfs(x+1,nc);
    // printf("ed %lld\n",x);
}
void input(){
    cin>>n>>k;
    cin>>ch;
}
void solve(){
    ch=" "+ch; len=K;
    dfs(1,0);
    if(len<K){
        for(ll i=1;i<=len;i++) cout<<ans2[i];
        cout<<"\n";
    }else cout<<"Impossible\n";
}
void solveA(){
    ll cn=n*(n+1)/2-1;
    if(cn>k){
        cout<<"Impossible\n";
        return;
    }else if(cn==k){
        cout<<ch<<"\n";
        return;
    }
    k-=cn; ch=" "+ch;
    for(ll i=1;i<n;i++){
        w[i]=i+1;
        v[i]=i*(i+1)/2;
    }
    for(ll i=0;i<n;i++)
        for(ll j=0;j<=k;j++) f[i][j]=INF;
    f[0][0]=0;
    for(ll i=1;i<n;i++){
        for(ll j=0;j<=k;j++){
            f[i][j]=f[i-1][j]; jc[i][j]=i-1;
            if(j>=v[i]){
                ll res=f[i][j-v[i]]+w[i];
                if(res<f[i][j]){
                    f[i][j]=res;
                    jc[i][j]=i;
                }
            }
        }
    }
    ll len=K,kn=0;
    for(ll j=0;j<=k;j++){
        if((k-j)%(n-1)) continue;
        ll nl=n+(k-j)/(n-1)+f[n-1][j];
        if(nl<len){
            len=nl;
            kn=j;
        }
    }
    if(len==K) cout<<"Impossible\n";
    else{
        for(ll i=1;i<=(k-kn)/(n-1);i++) cout<<"0";
        for(ll i=1;i<=n;i++) cout<<"0";
        ll in=n-1,jn=kn;
        while(in){
            ll jcc=jc[in][jn];
            if(jcc==in){
                cout<<"1";
                for(ll i=1;i<=in;i++) cout<<"0";
                jn-=v[in];
            }else in--;
        }
        cout<<"\n";
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ll c,t; cin>>c>>t;
    for(ll i=1;i<=t;i++){
        input();
        if(4<=c&&c<=6) solveA();
        else solve();
    }
    return 0;
}