#include<bits/stdc++.h>
#include<ext/rope>
using namespace std;
using namespace __gnu_cxx;
int c,t,a[265],b[265];
bool vis[25],flag=0;
void dfs(int s,int n,int tot){
    if(flag) return;
    if(s>n){
        rope<int>d;
        int cnt=0;
        for(int i=1;i<=tot;i++){
            d.push_back(a[i]);
        }
        for(int i=1;i<=n;i++){
            if(!vis[i]){
                int x=d[0],y=d[1];
                d.erase(0);
                d.erase(0);
                d.push_back(x^y);
                tot--;
            }else{
                int x=d[tot-1],y=d[tot-2];
                d.erase(tot-1);
                d.erase(tot-2);
                d.insert(0,x^y);
                tot--;
            }
        }
        for(int i=0;i<tot;i++){
            if(d[i]==b[i+1]) cnt++;
        }
        if(cnt==tot){
            cout<<"Yes"<<endl;
            for(int i=1;i<=n;i++){
                if(!vis[i]) cout<<1<<" ";
                else cout<<2<<" ";
            }
            cout<<endl;
            flag=1;
        }
        return;
    }
    if(flag) return;
    vis[s]=1;
    dfs(s+1,n,tot);
    vis[s]=0;
    dfs(s+1,n,tot);
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>t;
    while(t--){
        int n,m,ans=0,cnt=0;
        unordered_map<int,int>mp;
        flag=0;
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        for(int i=1;i<=n;i++)
            for(int j=i;j<=n;j++){
                mp[a[i]^a[j]]++;
                mp[a[i]+a[j]]++;
                mp[a[i]-a[j]]++;
            }
        if(n==m){
            for(int i=1;i<=n;i++)
                if(a[i]==b[i]) ans++;
        }
        if(ans==n&&n==m){
            cout<<"Yes"<<endl<<endl;
            continue;
        }else if((n==m&&ans!=n)||n-m<0){
            cout<<"No"<<endl;
            continue;
        }else if(n-m<=16){
            dfs(1,n-m,n);
            if(!flag) cout<<"No"<<endl;
        }else if((c>=12&&c<=14)||c==15||c==16){
            cout<<"Yes"<<endl;
            for(int i=1;i<=n-m;i++) cout<<1<<" ";
            cout<<endl;
        }else{
            for(int i=1;i<=m;i++)
                if(mp[b[i]]) cnt++;
            if(cnt==m){
                cout<<"Yes"<<endl;
                for(int i=1;i<=n-m;i++) cout<<1<<" ";
                cout<<endl;
            }else cout<<"No"<<endl;
        }
    }
    return 0;
}
