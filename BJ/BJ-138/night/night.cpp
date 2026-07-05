#include<bits/stdc++.h>
using namespace std;
const int N=255;
int c,t,n,m,a[N],b[N];
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    cin>>c>>t;
    while(t--){
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        bool ans=0;
        if(m==1){
            int x=0;
            for(int i=1;i<=n;i++) x^=a[i];
            if(x==b[1]){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++) cout<<1<<" ";
                cout<<"\n";
            }
            else cout<<"No\n";
            continue;
        }
        for(int i=0;i<(1<<(n-m));i++){
            deque<int> q;
            for(int j=1;j<=n;j++) q.push_back(a[j]);
            for(int j=0;j<n-m;j++){
                if((i>>j)&1){
                    int x=q.back(); q.pop_back();
                    int y=q.back(); q.pop_back();
                    q.push_front(x^y);
                }
                else{
                    int x=q.front(); q.pop_front();
                    int y=q.front(); q.pop_front();
                    q.push_back(x^y);
                }
            }
            bool flag=1;
            for(int j=1;j<=m;j++){
                if(q.front()!=b[j]){
                    flag=0;
                    break;
                }
                q.pop_front();
            }
            if(flag){
                ans=1;
                cout<<"Yes\n";
                for(int j=0;j<n-m;j++){
                    int x=((i>>j)&1)+1;
                    cout<<x<<" ";
                }
                cout<<"\n";
                break;
            }
        }
        if(!ans) cout<<"No\n";
    }
    return 0;
}