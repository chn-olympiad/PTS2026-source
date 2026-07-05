#include<bits/stdc++.h>
using namespace std;
constexpr int N=1e3+7;
int id,T,n,m,a[N],b[N],tmp[N];
void solve0(){
    for(int S=0;S<(1<<(n-m));++S){
        deque<int> now;
        for(int i=1;i<=n;++i) now.push_back(a[i]);
        for(int i=0;i<(n-m);++i)
            if((S>>i)&1){
                int a1=now.back();
                now.pop_back();
                int a2=now.back();
                now.pop_back();
                now.push_front(a1^a2);
            }
            else{
                int a1=now.front();
                now.pop_front();
                int a2=now.front();
                now.pop_front();
                now.push_back(a1^a2);
            }
        for(int i=1;i<=m;++i){
            if(b[i]!=now.front()) break;
            now.pop_front();
            if(i==m){
                cout<<"Yes\n";
                for(int j=0;j<(n-m);++j)
                    cout<<(((S>>j)&1)?(2):(1))<<" ";
                cout<<"\n";
                return ;
            }
        }
    }
    cout<<"No\n";
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false),cin.tie(nullptr),cout.tie(nullptr);
    cin>>id>>T;
    while(T--){
        cin>>n>>m;
        for(int i=1;i<=n;++i) cin>>a[i];
        for(int i=1;i<=m;++i) cin>>b[i];
        if(m==1){
            int ans=0;
            for(int i=1;i<=n;++i) ans^=a[i];
            cout<<((b[1]==ans)?("Yes"):("No"))<<"\n";
            if(b[1]==ans){
                for(int i=1;i<n;++i)
                    cout<<"1 ";
            }
            cout<<"\n";
            continue;
        }
        if(n<=16){solve0();continue;}
        cout<<"No\n";
    }
    return 0;
}