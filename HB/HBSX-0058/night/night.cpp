#include<iostream>
#include<cstdio>
#include<queue>
using namespace std;
int c,t,n,m,a[255],b[255];
deque<int> q;
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>c>>t;
    if(c==3)while(t--){
        cin>>n>>m;
        for(int i=1;i<=n;i++)cin>>a[i];
        for(int i=1;i<=m;i++)cin>>b[i];
        int k=a[1];
        for(int i=2;i<=n;i++)k^=a[i];
        if(k==b[1]){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)cout<<1<<" ";
            cout<<"\n";
        }else cout<<"No\n";
    }
    else if(c==1||c==2)while(t--){
        cin>>n>>m;
        for(int i=1;i<=n;i++)cin>>a[i];
        for(int i=1;i<=m;i++)cin>>b[i];
        bool flag=1;
        for(int i=0;i<(1<<n-m);i++){
            q.clear();
            for(int j=1;j<=n;j++)q.push_back(a[j]);
            for(int j=0;j<n-m;j++){
                if((i>>j)&1){
                    int t=q.front();q.pop_front();
                    q.push_back(t^q.front());
                    q.pop_front();
                }else{
                    int t=q.back();q.pop_back();
                    q.push_front(t^q.back());
                    q.pop_back();
                }
            }bool f=1;
            for(int j=1;j<=m;j++){
//                cout<<q.front()<<" ";
                if(b[j]!=q.front()){f=0;break;}
                q.pop_front();
            }
//            cout<<"\n";
            if(f){
                flag=0;
                cout<<"Yes\n";
                for(int j=0;j<n-m;j++){
                    if((i>>j)&1)cout<<1<<" ";
                    else cout<<2<<" ";
                }cout<<"\n";
                break;
            }
        }
        if(flag)cout<<"No\n";
    }
    else if(c==4||c==5||c==6)while(t--){
        cin>>n>>m;
        for(int i=1;i<=n;i++)cin>>a[i];
        for(int i=1;i<=m;i++)cin>>b[i];
        int k=a[1];
        for(int i=2;i<=n;i++)k^=a[i];
        if(k==b[1]^b[2]){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)cout<<2<<" ";
            cout<<"\n";
        }else cout<<"No\n";
    }
    return 0;
}
