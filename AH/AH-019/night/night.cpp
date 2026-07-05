/*

    \Zenith/ \Zenith/ \Zenith/

    \Zenith/ \Zenith/ \Zenith/

    \Zenith/ \Zenith/ \Zenith/

*/
#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
#define pb push_back
#define fi first
#define se second
using namespace std;
typedef pair<int,int>P;
const int MAXN=2005,inf=0x3f3f3f3f;
int n,m,a[MAXN],b[MAXN];
int c[MAXN],d[MAXN],ans;
void dfs(int x,deque<int>q){
    if(x==n-m){
        bool flag=1;
        for(int i=1;i<=m;i++)if(q[i-1]!=b[i])flag=0;
    if(flag){
    ans=1;
    for(int i=1;i<=n-m;i++)d[i]=c[i];
    }
    return ;
    }
    deque<int>t;t=q;
    int t1=t.front();t.pop_front();int t2=t.front();t.pop_front();
    t.push_back(t1^t2);
    c[x+1]=1;
    dfs(x+1,t);
    t=q;
    t1=t.back();t.pop_back();t1=t.back();t.pop_back();
    t.push_front(t1^t2);
    c[x+1]=2;
    dfs(x+1,t);
}
void solve(){
    cin>>n>>m;ans=0;deque<int>fs;
    for(int i=1;i<=n;i++)cin>>a[i],fs.pb(a[i]);

    for(int i=1;i<=m;i++)cin>>b[i];
    dfs(0,fs);
    if(ans==0)cout<<"No\n";
    else{
        cout<<"Yes\n";
        for(int i=1;i<=n-m;i++)cout<<d[i]<<" ";cout<<"\n";
    }
}
signed main(){
    ios::sync_with_stdio(0);cin.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int T,K;cin>>K>>T;
    while(T--)solve();
    return 0;
}
/*

7 5
7 1997
1111111
48 1592
111111111111111111111111111111111111111111111111
1 1997
1
47 560
11111111111111111111111111111111111111111111111
9 1202
111111111
*/

