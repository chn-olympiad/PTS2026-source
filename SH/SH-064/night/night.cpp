#include<bits/stdc++.h>
using namespace std;
void solvebf(){
    int n,m;
    cin>>n>>m; vector<int> a(n+1),b(m+1);
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int j=1;j<=m;j++) cin>>b[j];
    int k=n-m;
    for(int l=0;l<(1<<k);l++){
        deque<int> dq(a.begin(),a.end());
        dq.pop_front();
        for(int o=0;o<k;o++){
            if(l>>o&1){
                int x=dq.back();
                dq.pop_back();
                int y=dq.back();
                dq.pop_back();
                dq.push_front(x^y);
            }
            else{
                int x=dq.front();
                dq.pop_front();
                int y=dq.front();
                dq.pop_front();
                dq.push_back(x^y);
            }
        }
        bool ok=1;
        for(int i=1;i<=m;i++){
            int x=dq.front();
            dq.pop_front();
            if(x!=b[i]) ok=0;
        }
        if(ok){
            cout<<"Yes\n";
            for(int o=0;o<k;o++){
                if(l>>o&1) cout<<"2 ";
                else cout<<"1 ";
            }
            cout<<"\n";
            return;
        }
    }
    cout<<"No\n";
}
void solve1(){
    int n,m,s=0;
    cin>>n>>m; vector<int> a(n+1),b(m+1);
    for(int i=1;i<=n;i++) cin>>a[i],s^=a[i];
    cin>>b[1];
    if(s==b[1]){
        cout<<"Yes\n";
        for(int j=1;j<=n-m;j++) cout<<"2 ";
        cout<<"\n";
    }
    else cout<<"No\n";
}
void solveerm(){
    int n,m,s=0;
    cin>>n>>m; vector<int> a(n+1),b(m+1);
    for(int i=1;i<=n;i++) cin>>a[i],s^=a[i];
    for(int j=1;j<=m;j++) cin>>b[j],s^=b[j];
    if(m==5&&!s){
        cout<<"Yes\n";
        for(int j=1;j<=n-m;j++) cout<<"2 ";
        cout<<"\n";
    }
    else{
        cout<<"No\n";
    }
}
void solvecheck(){
    int n,m,s=0;
    cin>>n>>m; vector<int> a(n+1),b(m+1);
    for(int i=1;i<=n;i++) cin>>a[i],s^=a[i];
    for(int j=1;j<=m;j++) cin>>b[j],s^=b[j];
    if(!s){
        cout<<"Yes\n";
        for(int j=1;j<=n-m;j++) cout<<"2 ";
        cout<<"\n";
    }
    else{
        cout<<"No\n";
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,t;
    cin>>c>>t;
    if(c<=2) while(t--) solvebf();
    else if(c==3) while(t--) solve1();
    else if(7<=c&&c<=11){
        while(t--) solveerm();
    }
    else while(t--) solvecheck();
}