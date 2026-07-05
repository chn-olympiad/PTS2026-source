#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define MOD 998244353

ll n,m,a[410],b[410];

ll tmp[20][20];

ll stk[20];

bool dfs(ll len){
    if(len==m){
        for(int i=1;i<=m;i++){
            if(tmp[i][m]!=b[i]) return false;
            return true;
        }
    }
    //Choose 1
    for(int i=1;i<=len-1;i++){
        tmp[i][len-1]=0;
    }
    for(int i=3;i<=len;i++){
        tmp[i-2][len-1]=tmp[i][len];
    }
    tmp[len-1][len-1]=tmp[1][len]^tmp[2][len];
    stk[len]=1;
    if(dfs(len-1)) return true;
    //Choose 2
    for(int i=1;i<=len-1;i++){
        tmp[i][len-1]=0;
    }
    for(int i=1;i<=len-2;i++){
        tmp[i+1][len-1]=tmp[i][len];
    }
    tmp[1][len-1]=tmp[len-1][len]^tmp[len][len];
    stk[len]=2;
    if(dfs(len-1)) return true;
    return false;
}

void solve(){
    ll sa=0,sb=0;
    cin>>n>>m;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        sa^=a[i];
    }
    for(int i=1;i<=m;i++){
        cin>>b[i];
        sb^=b[i];
    }
    if(n<=16){
        for(int i=1;i<=n;i++) tmp[i][n]=a[i];
        if(dfs(n)){
            cout<<"Yes"<<endl;
            for(int i=n;i>m;i--) cout<<stk[i]<<' ';
            cout<<endl;
        }else{
            cout<<"No"<<endl;
        }
        return;
    }
    if(sa==sb){
        cout<<"Yes"<<endl;
        for(int i=1;i<=n-m;i++) cout<<1<<endl;
    }else cout<<"No"<<endl;
}

int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ll c,T;
    cin>>c>>T;
    while(T--){
        solve();
    }
    fclose(stdin);
    fclose(stdout);
    return 0;
}
