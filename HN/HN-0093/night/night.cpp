#include<bits/stdc++.h>
#define int long long
#define N 1000005
using namespace std;
int n,m;
int a[N],b[N];
deque<int> q;
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin.tie(0)->sync_with_stdio(0);
    int c,T;
    cin>>c>>T;
    while(T--){
        cin>>n>>m;
        if(n<=16){
            for(int i=1;i<=n;i++) cin>>a[i];
            deque<int> q,q1;
            for(int i=1;i<=m;i++) cin>>b[i],q1.push_back(b[i]);
            for(int i=0;i<(1<<n-m);i++){
                q.clear();
                for(int j=1;j<=n;j++) q.push_back(a[j]);
                for(int j=0;j<n-m;j++){
                    if(i>>j&1){
                        int t1=q.front(); q.pop_front();
                        int t2=q.front(); q.pop_front();
                        q.push_back(t1^t2);
                    }
                    else{
                        int t1=q.back(); q.pop_back();
                        int t2=q.back(); q.pop_back();
                        q.push_front(t1^t2);
                    }
                }
                if(q==q1){
                    cout<<"Yes\n";
                    for(int j=0;j<n-m;j++) cout<<(!(i>>j&1)+1)<<" ";
                    cout<<"\n";
                    goto ext;
                }
            }
            cout<<"No\n";
            ext:;
        }
        else{
            for(int i=1;i<=n;i++) cin>>a[i];
            for(int i=1;i<=m;i++) cin>>b[i];
            int r1=0;
            for(int i=1;i<=n;i++) r1^=a[i];
            int r2=0;
            for(int i=1;i<=m;i++) r2^=b[i];
            if(r1^r2){
                cout<<"No\n";
                continue;
            }
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++) cout<<1<<" ";
            cout<<"\n";
        }
    }
}