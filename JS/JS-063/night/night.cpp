#include<bits/stdc++.h>
#define int long long
#define N 1000005
#define INF 1e18
using namespace std;
int c,T,n,m,a[N],b[N],f[N],q1,q2,L,R,d[N],cnt;
deque<int>q;
void solve1(){
    if(q1!=q2){
        cout<<"No"<<'\n';
        return;
    }
    cout<<"Yes"<<'\n';
    for(int i=1;i<=n-m;i++) cout<<1<<" "; cout<<'\n';
}
bool check(){
    while(!q.empty()) q.pop_front();
    for(int i=1;i<=n;i++) q.push_back(a[i]);
    for(int i=1,t1,t2;i<=n-m;i++){
        if(!d[i]) t1=q.front(),q.pop_front(),t2=q.front(),q.pop_front(),q.push_back(t1^t2);
        else t1=q.back(),q.pop_back(),t2=q.back(),q.pop_back(),q.push_front(t1^t2);
    }
    for(int i=1;i<=m;i++){
        if(q.front()!=b[i]) return 0;
        q.pop_front();
    }
    return 1;
}
void solve2(){
    for(int i=0,cnt,tmp;i<(1<<(n-m));i++){
        cnt=0,tmp=i;
        while(cnt<n-m) d[++cnt]=tmp%2,tmp/=2;
        if(check()){
            cout<<"Yes"<<'\n';
            for(int j=1;j<=n-m;j++) cout<<d[j]+1<<" ";
            cout<<'\n'; return;
        }
    }
    cout<<"No"<<'\n';
}
signed main(){
    ios::sync_with_stdio(false);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>T;
    while(T--){
        cin>>n>>m,q1=q2=0;
        for(int i=1;i<=n;i++) cin>>a[i],q1^=a[i];
        for(int i=1;i<=m;i++) cin>>b[i],q2^=b[i];
        if(c==3) solve1();
        else solve2();
    }
    return 0;
}