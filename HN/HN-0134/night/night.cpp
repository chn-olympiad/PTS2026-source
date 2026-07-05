#include<bits/stdc++.h>
using namespace std;
int type,n,m;
const int N=1000;
int a[N+5],b[N+5];
int f[N+5][N+5],g[N+5][N+5];
void solve(){
    cin>>n>>m;
    for(int i=1;i<=n;++i) cin>>a[i];
    for(int i=1;i<=m;++i) cin>>b[i];
    if(type<=2){
        for(int i=0;i<(1<<(n-m));++i){
            int head=501,tail=500+n;
            //cout<<i<<"\n";
            for(int j=1;j<=n;++j){
                a[j+500]=a[j];
            }
            for(int j=0;j<n-m;++j){
                //cout<<2-((i>>j)&1)<<" \n"[j==n-m-1];
                if((i>>j)&1){
                    a[++tail]=a[head]^a[head+1];
                    head+=2;
                }
                else{
                    a[--head]=a[tail]^a[tail-1];
                    tail-=2;
                }
            }
            //cout<<tail-head+1<<"\n";
            bool flag=true;
            for(int j=head;j<=tail;++j){
                //cout<<a[j]<<" \n"[j==tail];
                if(a[j]!=b[j-head+1]){
                    flag=false;
                }
            }
            //cout<<"\n";
            if(flag){
                cout<<"Yes\n";
                for(int j=0;j<n-m;++j){
                    cout<<2-((i>>j)&1)<<" \n"[j==n-m-1];
                }
                if(n==m) cout<<"\n";
                return;
            }
        }
        cout<<"No\n";
        return;
    }/*
    else if(7<=type&&type<=11){
        f[3][3]=1;
        for(int j=4;j<=n;++j){
            for(int k=0;k<=4;++k){

            }
        }
    }*/
    int res=b[1];
    for(int i=1;i<=n;++i){
        res^=a[i];
    }
    if(res==0){
        cout<<"Yes\n";
        for(int i=0;i<n-m;++i){
            cout<<1<<" \n"[i==n-m-1];
        }
        return;
    }
    else cout<<"No\n";
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    int Tcases=1;
    cin>>type>>Tcases;
    while(Tcases--) solve();
    return 0;
}
/*
0 1
5 3
2 3 4 5 6
6 1 1
5 6 1 2 8 0
8 5 6 1 2
3 8 5 6
3 3 8
11 3
*/
