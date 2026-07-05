#include<bits/stdc++.h>
#define rep(i,l,r) for(int i=l;i<=r;i++)
#define rrep(i,r,l) for(int i=r;i>=l;i--)
#define pb push_back
#define stf shrink_to_fit
using namespace std;
typedef long long ll;
int n,m;
int A[300],B[300];
namespace s1{
    void solve(){
        assert(m==1);
        rep(i,1,n){
            B[1]^=A[i];
        }
        if(B[1]==0){
            cout<<"Yes\n";
            rep(i,2,n){
                cout<<1<<" ";
            }
            cout<<"\n";
        }else{
            cout<<"No\n";
        }
    }
}
namespace s2{
    bool solved=false;
    vector<int>ans;
    void check(int l,int r){
        rep(i,1,m){
            if(A[l+i-1]!=B[i]){
                return;
            }
        }
        cout<<"Yes\n";
        for(int x:ans){
            cout<<x<<" ";
        }
        cout<<"\n";
        solved=true;
    }
    void dfs(int l,int r){
		//cout<<l<<" "<<r<<endl;
        if(solved){
            return;
        }
        if(r-l+1==m){
            check(l,r);
            return;
        }
        A[r+1]=A[l]^A[l+1];
        ans.pb(1);
        dfs(l+2,r+1);
        ans.pop_back();
        A[l-1]=A[r+1]^A[r];
        ans.pb(2);
        dfs(l-1,r-2);
        ans.pop_back();
    }
    void solve(){
        solved=false;
        rep(i,1,n){
            A[i+99]=A[i];
        }
        dfs(100,n+100);
        if(!solved){
            cout<<"No\n";
        }
    }
}
int main(){
    ios::sync_with_stdio(false);cin.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,t;
    cin>>c>>t;
    while(t--){
        cin>>n>>m;
        rep(i,1,n){
            cin>>A[i];
        }
        rep(i,1,m){
            cin>>B[i];
        }
        if(c==3){
            s1::solve();
        }else{
			s2::solve();
		}
    }
    return 0;
}
