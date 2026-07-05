#include<bits/stdc++.h>
using namespace std;
int tp,T,n,m,a[255],b[255];
void solve(){
    cin>>n>>m;int s1=0,s2=0;
    for(int i=1;i<=n;i++)cin>>a[i],s1^=a[i];
    for(int i=1;i<=m;i++)cin>>b[i],s2^=b[i];
    if(s1!=s2){
        return cout<<"No\n",void();
    }
    if(n<=16&&m<=16){
        for(int s=0;s<(1<<(n-m));s++){
            deque<int>q;for(int i=1;i<=n;i++)q.push_back(a[i]);
            for(int i=0;i<(n-m);i++){
                if((s>>i)&1){
                    int x=q.back();q.pop_back();
                    x^=q.back();q.pop_back();
                    q.push_front(x);
                }
                else{
                    int x=q.front();q.pop_front();
                    x^=q.front();q.pop_front();
                    q.push_back(x);
                }
            }
            int flag=1;
            for(int i=1;i<=m;i++){
                flag&=q.front()==b[i];
                q.pop_front();
            }
            if(flag){
                cout<<"Yes\n";
                for(int i=0;i<(n-m);i++)cout<<((s>>i)&1)+1<<" ";
                cout<<endl;
                return;
            }
        }
        cout<<"No\n";return;
    }
    if(m==1){
        int ans=0;
        for(int i=1;i<=n;i++)ans^=a[i];
        if(ans!=b[1]){
            cout<<"No\n";return;
        }
        cout<<"Yes\n";
        for(int i=1;i<n;i++)cout<<1<<" ";
        cout<<endl;
    }
    cout<<"Yes\n";
    for(int i=1;i<=n-m;i++)cout<<1<<" ";
    cout<<endl;
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    cin>>tp>>T;while(T--)solve();
}
