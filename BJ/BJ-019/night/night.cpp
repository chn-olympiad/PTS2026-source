#include<bits/stdc++.h>
using namespace std;
const int N=255;
int wst,T;
int n,m;
int a[N],b[N];
void solve1(){
    deque<int>q;
    for(int i=0;i<(1<<(n-m));i++){
        for(int j=1;j<=n;j++)q.push_back(a[j]);
        for(int j=1;j<=n-m;j++){
            if((i>>(j-1))&1){
                int x=q.front();q.pop_front();
                int y=q.front();q.pop_front();
                q.push_back(x^y);
            }
            else{
                int x=q.back();q.pop_back();
                int y=q.back();q.pop_back();
                q.push_front(x^y);
            }
        }
        int flag=1;
        for(int j=1;j<=m;j++){
            //cout<<"??"<<q.front()<<" "<<b[j]<<'\n';
            if(q.front()!=b[j])flag=0;
            q.pop_front();
        }
        //cout<<q.size()<<'\n';
        if(flag){
            cout<<"Yes"<<'\n';
            for(int j=1;j<=n-m;j++){
                if((i>>(j-1))&1)cout<<1<<" ";
                else cout<<2<<" ";
            }
            cout<<'\n';
            return;
        }
    }
    cout<<"No"<<'\n';
}
void solve2(){
    int ans1=0;
    for(int i=1;i<=n;i++)ans1^=a[i];
    if(ans1==b[1]){
        cout<<"Yes"<<'\n';
        for(int i=1;i<=n-m;i++)cout<<1<<" ";
        cout<<'\n';
    }
    else{
        cout<<"No"<<'\n';
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>wst>>T;
    while(T--){
        cin>>n>>m;
        for(int i=1;i<=n;i++)cin>>a[i];
        for(int i=1;i<=m;i++)cin>>b[i];
        if(1<=wst&&wst<=2)solve1();
        else if(wst==3) solve2();
    }
    return 0;
}
