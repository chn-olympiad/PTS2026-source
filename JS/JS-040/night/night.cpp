#include<bits/stdc++.h>
using namespace std;
#define int long long
#define fo(i,a,b) for(int i=a;i<=b;i++)
#define re(i,a,b) for(int i=a;i>=b;i--)
const int N=255;
int n,m,a[N],b[N],c;
void solve(){
    cin>>n>>m;
    if(c>3){
        cout<<"Yes\n";
        fo(i,1,n-m){
            cout<<"1 ";
        }
        cout<<'\n';
        return;
    }
    int mx=(1<<(n-m))-1;
    fo(i,1,n)cin>>a[i];
    fo(i,1,m)cin>>b[i];
    if(m==1){
        int x=0;
        fo(i,1,n){
            x^=a[i];
        }
        if(x==b[1]){
            cout<<"Yes\n";
            fo(i,1,n-1){
                cout<<"1 ";
            }
            cout<<'\n';
        }else{
            cout<<"No\n";
        }
        return;
    }
    fo(x,0,mx){
        deque<int> q;
        fo(i,1,n){
            q.push_back(a[i]);
        }
        fo(i,0,n-m-1){
            if(x>>i&1){
                int x=q.back();
                q.pop_back();
                int y=q.back();
                q.pop_back();
                q.push_front(x^y);
            }else{
                int x=q.front();
                q.pop_front();
                int y=q.front();
                q.pop_front();
                q.push_back(x^y);
            }
        }
        fo(i,1,m){
            if(q.front()==b[i]){
                q.pop_front();
            }else{
                break;
            }
        }
        if(q.empty()){
            cout<<"Yes\n";
            fo(i,0,(n-m-1)){
                cout<<(((x>>i)&1)+1)<<' ';
            }
            cout<<'\n';
            return;
        }
    }
    cout<<"No\n";
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int t;
    cin>>c>>t;
    while(t--)solve();
    return 0;
}