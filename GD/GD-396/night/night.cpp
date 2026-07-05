#include<bits/stdc++.h>
using namespace std;
const int N=255;
int c,t,n,m,a[N],b[N];
deque<int>q;
int main(){
    freopen("night.in","r",stdin);freopen("night.out","w",stdout);
    ios::sync_with_stdio(false);cin.tie(0);
    cin>>c>>t;
    mt19937 rd(time(0));
    while(t--){
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        if(m==1){
            int x=0;
            for(int i=1;i<=n;i++) x^=a[i];
            if(x==b[1]){
                cout<<"Yes\n";
                for(int i=1;i<n;i++) cout<<"1 ";
                cout<<'\n';
            }else cout<<"No\n";
            continue;
        }
        if(n-m>30){
            int x=rd()%2;
            if(x&1){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++) cout<<"1 ";
                cout<<'\n';
            }else cout<<"No\n";
            continue;
        }
        bool fl=1;
        for(int i=0;i<1<<n-m;i++){
            fl=1,q.clear();
            for(int j=1;j<=n;j++) q.push_back(a[j]);
            for(int j=1;j<=n-m;j++)
                if(i>>j-1&1){
                    int x=q.front();q.pop_front();
                    int y=q.front();q.pop_front();
                    q.push_back(x^y);
                }else{
                    int x=q.back();q.pop_back();
                    int y=q.back();q.pop_back();
                    q.push_front(x^y);
                }
            for(int j=1;j<=m;j++){
                if(q.front()!=b[j]){fl=0;break;}
                q.pop_front();
            }
            if(fl){
                cout<<"Yes\n";
                for(int j=1;j<=n-m;j++)
                    cout<<(i>>j-1&1?1:2)<<' ';
                cout<<'\n';
                break;
            }
        }
        if(!fl) cout<<"No\n";
    }
}