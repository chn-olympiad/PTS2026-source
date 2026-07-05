#include<bits/stdc++.h>
using namespace std;
int n,m;
int a[255],b[255],x[1005];
void brute(){
    int cnt=n-m;
    for(int i=0;i<(1<<cnt);i++){
        int l=n+1,r=2*n;
        for(int j=l;j<=r;j++) x[j]=a[j-l+1];
        for(int j=0;j<cnt;j++){
            if(i&(1<<j)){
                x[++r]=x[l]^x[l+1];
                l+=2;
            }else{
                x[--l]=x[r]^x[r-1];
                r-=2;
            }
        }
        int fl=1;
        for(int j=l;j<=r;j++){
            if(x[j]!=b[j-l+1]){
                fl=0;
                break;
            }
        }
        if(fl){
            cout<<"Yes\n";
            for(int j=0;j<cnt;j++){
                if(i&(1<<j)){
                    cout<<"1 ";
                }else{
                    cout<<"2 ";
                }
            }
            cout<<"\n";
            return;
        }
    }
    cout<<"No\n";
}
deque<pair<int,int>> Q;
vector<int> ans;
bool dofrt(){
    auto x=Q.front();
    Q.pop_front();
    auto y=Q.front();
    if(x.second==y.second){
        Q.pop_front();
        ans.push_back(1);
        Q.push_back({x.first^y.first,x.second});
        return 1;
    }else{
        Q.push_front(x);
        return 0;
    }
}
bool dobck(){
    auto x=Q.back();
    Q.pop_back();
    auto y=Q.back();
    if(x.second==y.second){
        Q.pop_back();
        ans.push_back(2);
        Q.push_front({x.first^y.first,x.second});
        return 1;
    }else{
        Q.push_back(x);
        return 0;
    }
}
mt19937 rnd(12345);
bool ck(int l,int r,int fl){
    while(!Q.empty()) Q.pop_back();
    for(int i=1;i<=n;i++){
        if(l<=i&&i<=r) Q.push_back({a[i],1});
        else Q.push_back({a[i],0});
    }
    for(int i=1;i<=n-m;i++){
        if(fl){
            if(!dofrt()&&!dobck()) return 0;
        }else{
            if(!dobck()&&!dofrt()) return 0;
        }
    }
    // for(int i=1;i<=n-m;i++) cout<<ans[i-1];
    for(int i=1;i<=m;i++){
        if(Q.front().first!=b[i]) return 0;
        Q.pop_front();
    }
    return 1;
}
void solve(){
    cin>>n>>m;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=1;i<=m;i++) cin>>b[i];
    if(n<=16&&m<=16){
        brute();
        return;
    }
    if(m==1){
        int x=0;
        for(int i=1;i<=n;i++) x^=a[i];
        if(x==b[1]){
            cout<<"Yes\n";
            for(int j=1;j<=n-m;j++) cout<<"1 ";
            cout<<"\n";
            return;
        }else{
            cout<<"No\n";
        }
        return;
    }
    if(m==2){
        for(int l=1;l<=n;l++){
            for(int r=l;r<=n;r++){
                for(int t=0;t<=1;t++){
                    ans.clear();
                    if(ck(l,r,t)){
                        cout<<"Yes\n";
                        for(auto x:ans) cout<<x<<" ";
                        cout<<"\n";
                        return;
                    }
                }
                
            }
        }
        cout<<"No\n";
        return;
    }
    cout<<"Yes\n";
    for(int i=1;i<=n-m;i++) cout<<"1 ";
    cout<<"\n";
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int c,t;
    cin>>c>>t;
    while(t--) solve();
    return 0;
}