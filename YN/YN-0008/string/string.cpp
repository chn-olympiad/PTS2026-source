#include<bits/stdc++.h>
using namespace std;
namespace Z3k7223{
    const int N=210;
    int n,k;
    char s[N],t[N];
    bool cmp(int l,int r){
        for(int i=0;i<(r-l+1);i++){
            if(s[i]!=t[l+i]){
                return t[l+i]<s[i];
            }
        }
        return r-l+1<n;
    }
    bool check(int lim){
        int f=0;
        for(int i=1;i<=lim-n+1;i++){
            int r=1;
            for(int j=0;j<n;j++){
                if(t[i+j]!=s[j])r=0;
            }
            if(r)f=1;
        }
        if(!f)return 0;
        int cnt=0;
        for(int l=1;l<=lim;l++){
            for(int r=l;r<=lim;r++){
                if(cmp(l,r))++cnt;
                if(cnt>k)return 0;
            }
        }
        return cnt==k;
    }
    int flag=0;
    void dfs(int x,int lim){
        if(flag)return;
        if(x>lim){
            if(check(lim)){
                for(int i=1;i<=lim;i++)cout<<t[i];
                cout<<'\n';
                flag=1;
            }
            return;
        }
        t[x]='0';
        dfs(x+1,lim);
        if(flag)return;
        t[x]='1';
        dfs(x+1,lim);
        if(flag)return;
    }
    void suba(){
        flag=0;
        for(int i=n;i<=15;i++){
            dfs(1,i);
            if(flag)return;
        }
        cout<<"Impossible\n";
    }
    int t[N];
    void subb(){
        int r0=0;
        for(int i=1;i<n;i++){
            r0+=n-i+1;
        }
        if(r0>k){
            cout<<"Impossible\n";
            return;
        }
        
    }
    void solve(){
        cin>>n>>k>>s;
        int sum=0;
        for(int i=0;i<n;i++){
            sum+=(s[i]-'0');
        }
        if(sum)suba();
        else subb();
    }
    void main(){
        int c,t;
        cin>>c>>t;
        while(t--){
            solve();
        }
    }
    #undef ll
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    Z3k7223::main();
    return 0;
}