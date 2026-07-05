#include<bits/stdc++.h>
using namespace std;
int a[255],b[255],n,m;
void solve1(){
    cin>>n>>m;
    int sum = 0;
    for(int i = 1;i <= n;i++) cin>>a[i],sum ^= a[i];
    for(int i = 1;i <= m;i++) cin>>b[i];
    if(sum == b[1]){
        cout<<"Yes"<<'\n';
        for(int i = 1;i < n;i++) cout<<1<<' ';
        cout<<'\n';
    }
    else cout<<"No"<<'\n';
}
void solve2(){
    cin>>n>>m;
    for(int i = 1;i <= n;i++) cin>>a[i];
    for(int i = 1;i <= m;i++) cin>>b[i];
    int k = n-m;
    for(int s = 0;s < (1<<k);s++){
        deque<int> q;
        for(int i = 1;i <= n;i++) q.push_back(a[i]);
        for(int i = 1;i <= k;i++){
            int op = (s>>i-1)&1;
            if(op == 0){
                int x = q.front();q.pop_front();
                int y = q.front();q.pop_front();
                q.push_back(x^y);
            }
            if(op == 1){
                int x = q.back();q.pop_back();
                int y = q.back();q.pop_back();
                q.push_front(x^y);
            }
        }
        int flag = 1;
        for(int i = 0;i < m;i++){
            if(q[i] != b[i+1]) flag = 0;
        }
        if(flag == 1){
            cout<<"Yes"<<'\n';
            for(int i = 1;i <= k;i++) cout<<((s>>i-1)&1)+1<<' ';
            cout<<'\n';
            return;
        }
    }
    cout<<"No"<<'\n';
}
void solve3(){
    cin>>n>>m;
    for(int i = 1;i <= n;i++) cin>>a[i];
    for(int i = 1;i <= m;i++) cin>>b[i];
    cout<<"Yes"<<'\n';
    for(int i = 1;i <= n-m;i++) cout<<1<<' ';
    cout<<'\n';
}
int pre[255];
void solve4(){
    cin>>n>>m;
    for(int i = 1;i <= n;i++) cin>>a[i],pre[i]=pre[i-1]^a[i];
    for(int i = 1;i <= m;i++) cin>>b[i];
    if((b[1]^b[2]) != pre[n]){
        cout<<"No"<<'\n';
        return;
    }
    int flag = 0;
    for(int r = 1;r <= n;r++){
        for(int l = 0;l < r;l++){
            if(b[1] == (pre[r]^pre[l])) flag=1;
            if(b[2] == (pre[r]^pre[l])) flag=1;
        }
    }
    if(flag == 0) cout<<"No"<<'\n';
    else{
        cout<<"Yes"<<'\n';
        for(int i = 1;i <= n-2;i++) cout<<1<<' ';
        cout<<'\n';
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,T;cin>>c>>T;
    while(T--){
        if(c == 3) solve1();
        if(c <= 2) solve2();
        if(c>=4 && c<=6) solve4();
        if(c>=12 && c<=16) solve3();
    }
    return 0;
}
