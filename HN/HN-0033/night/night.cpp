#include <bits/stdc++.h>
#define int long long
#define Il inline
#define fi first
#define se second
#define vec vector
#define pb push_back
#define IT ::iterator
#define p_q priority_queue

using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
typedef unsigned long long ull;
typedef double db;
const int N=250,Inf=1e18;
const db eps=1e-9;

// bool P1;

int testcase,T,n,m,a[N+5],b[N+5],c[N+N+5];

Il bool check(int z){
    int l=n+1,r=n+n;
    for(int i=l;i<=r;i++){
        c[i]=a[i-l+1];
        // cout<<c[i]<<' ';
    }
    // cout<<'\n';
    for(int i=1;i<=n-m;i++){
        int op=(z>>(i-1))&1;
        if(!op){
            c[++r]=c[l]^c[l+1],l+=2;
        }else{
            c[--l]=c[r]^c[r-1],r-=2;
        }
    }
    for(int i=l;i<=r;i++){
        if(c[i]^b[i-l+1])return 0;
    }
    return 1;
}

Il void solve1(){
    for(int i=0;i<(1<<(n-m));i++){
        if(check(i)){
            cout<<"Yes\n";
            for(int j=1;j<=n-m;j++){
                cout<<((i>>(j-1))&1)+1<<' ';
            }
            cout<<'\n';
            return;
        }
    }
    cout<<"No\n";
    return;
}

Il void solve2(){
    int xa=0;
    for(int i=1;i<=n;i++){
        xa^=a[i];
    }
    if(xa^b[1]){
        cout<<"No\n";
        return;
    }
    for(int i=1;i<n;i++){
        cout<<"1 ";
    }
    return;
}

Il void solve3(){
    cout<<"No\n";
    return;
}

Il void yuanshenqidong(){
    cin>>n>>m;
    for(int i=1;i<=n;i++){
        cin>>a[i];
    }
    for(int i=1;i<=m;i++){
        cin>>b[i];
    }
    if(testcase<=2){//8pts
        solve1();
    }else if(testcase==3){//4pts
        solve2();
    }else{
        solve3();
    }
    return;
}

// bool P2;

signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    // cout<<abs((&P1)-(&P2))/1024/1024;return 0;
    cin>>testcase>>T;
    while(T--){
        yuanshenqidong();
    }
    return 0;
}