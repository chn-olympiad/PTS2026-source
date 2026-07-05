#include <bits/stdc++.h>
using namespace std;
constexpr int N=5e2+2;
int n,m,a[N],sum[N],b[N];
pair<int,int>check1(){
    map<int,int>mp;
    for(int i=1;i<=n;i++){
        mp[sum[i-1]]=i-1;
        if(mp.find(sum[i]^b[1])!=mp.end())return {mp[sum[i]^b[1]],i};
    }
    return {-1,-1};
}
void solve(){
    cin>>n>>m;
    for(int i=1;i<=n;i++)cin>>a[i],a[i+n]=a[i];
    for(int i=1;i<=m;i++)cin>>b[i],b[i+n]=b[i];
    for(int i=1;i<=n*2;i++)sum[i]=sum[i-1]^a[i];
    int _s=0;
    for(int i=1;i<=m;i++)_s^=b[i];
    if(sum[n]!=_s){cout<<"No\n";return;}
    pair<int,int>x=check1();
    if(x.first==-1){
        for(int i=1;i<n;i++)swap(b[i],b[i+1]);
        x=check1();
    }
    if(x.first==-1){cout<<"No\n";return;}
    // cerr<<x.first<<' '<<x.second<<'\n';
    vector<int>pos(1,x.first);
    for(int i=1,j=x.first;i<=m;i++,j=pos.back()){
        for(int k=j+1;k-x.first<=n;k++)if((sum[k]^sum[j])==b[i]){
            pos.push_back(k%n);break;
        }
        if(j==pos.back()){cout<<"No\n";return;}
    }
    if(pos.back()!=x.first)pos.back()=x.first;
    // for(int x:pos)cerr<<x<<' ';cerr<<'\n';
    if(!pos.back())pos.back()=n;
    else{
        int res=0;
        for(;res+1<pos.size();res++)if(pos[res+1]<pos[res])break;
        vector<int>tmp;
        for(int i=res;i<pos.size();i++)tmp.push_back(pos[i]);
        for(int i=0;i<res;i++)tmp.push_back(pos[i]);
        pos=tmp;
    }
    // for(int x:pos)cerr<<x<<' ';cerr<<'\n';
    int p=0;
    vector<int>ans;
    for(int i=0;i+1<pos.size();i++){
        int l=pos[i],r=pos[i+1];
        if(r<l)r+=n,p+=n;
        // cerr<<' '<<l<<' '<<p<<' '<<r<<'\n';
        if(r-l==1)continue;
        int ll=p-l,rr=r-p;
        for(;ll>=2&&rr>=2;ll--,rr--)ans.push_back(1),ans.push_back(2);
        if(!ll){
            if(rr%3==0||rr%3==2){cout<<"No\n";return;}
            for(;rr>1;rr-=3)ans.push_back(1),ans.push_back(1),ans.push_back(2);
            p=l;
        }else if(!rr){
            if(ll%3==0||ll%3==2){cout<<"No\n";return;}
            for(;ll>1;ll-=3)ans.push_back(2),ans.push_back(2),ans.push_back(1);
            p=r%n;
        }else{
            if(ll==1&&rr==1){cout<<"No\n";return;}
            if(ll==1&&rr==2)ans.push_back(1),ans.push_back(2),p=l;
            if(ll==2&&rr==1)ans.push_back(2),ans.push_back(1),p=r%n;
        }
    }
    cout<<"Yes\n";
    if(ans.size()<n-m){ans.resize(n-m);for(int i=0;i<n-m;i++)ans[i]=1;}
    for(int i=0;i<n-m;i++)cout<<ans[i]<<' ';cout<<'\n';
}
void subtask1(){
    int n,m;cin>>n>>m;
    vector<int>a(n+1),b(m+1);
    for(int i=1;i<=n;i++)cin>>a[i];
    for(int i=1;i<=m;i++)cin>>b[i];
    for(int i=0;i<1<<n-m;i++){
        deque<int>q;
        for(int j=1;j<=n;j++)q.push_back(a[j]);
        for(int j=0;j<n-m;j++)
            if(i>>j&1){int x=q.back();q.pop_back();q.push_front(x^q.back());q.pop_back();}
            else{int x=q.front();q.pop_front();q.push_back(x^q.front());q.pop_front();}
        bool fl=1;
        for(int j=1;j<=m;j++,q.pop_front())if(b[j]!=q.front()){fl=0;break;}
        if(fl){
            cout<<"Yes\n";
            for(int j=0;j<n-m;j++)cout<<((i>>j&1)+1)<<' ';cout<<'\n';
            return;
        }
    }
    cout<<"No\n";
}
void subtask2(){
    int n,m;cin>>n>>m;
    vector<int>a(n+1),b(m+1);
    for(int i=1;i<=n;i++)cin>>a[i];
    for(int i=1;i<=m;i++)cin>>b[i];
    int sum=0;
    for(int i=1;i<=n;i++)sum^=a[i];
    if(sum==b[1]){
        cout<<"Yes\n";
        for(int i=1;i<=n-m;i++)cout<<'1'<<' ';cout<<'\n';
    }else cout<<"No\n";
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,t;cin>>c>>t;
    while(t--){
        if(c==1||c==2)subtask1();
        if(c==3)subtask2();
        solve();
    }
    return 0;
}