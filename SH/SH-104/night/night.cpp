#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll n,m,f;
ll a[300005],b[100005];
vector<ll> v,v2,ans;
void dfs(ll dep){
    if(f==1)return;
    if(dep==n-m+1){
        ll flag=1,cnt=0;
        for(auto i:v){
            cnt++;
            if(i!=b[cnt]){
                flag=0;
                break;
            }
        }
        if(flag==1){
            ans=v2;
            f=1;
        }
        return;
    }
    vector<ll> tmp;
    tmp=v;
    v.clear();
    for(ll i=2;i<tmp.size();i++){
        v.push_back(tmp[i]);
    }
    v.push_back(tmp[0]^tmp[1]);
    v2.push_back(1);
    //cout<<v.size()<<" "<<tmp.size()<<endl;
    dfs(dep+1);
    v2.pop_back();
    v.clear();
    ll sz=(ll)tmp.size()-1;
    v.push_back(tmp[sz-1]^tmp[sz]);
    for(ll i=0;i<sz-1;i++){
        v.push_back(tmp[i]);
    }
    v2.push_back(2);
    dfs(dep+1);
    v2.pop_back();
    v.clear();
    v=tmp;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    ll c,t;
    cin>>c>>t;
    while(t--){
        cin>>n>>m;
        v2.clear();
        ans.clear();
        v.clear();
        f=0;
        for(ll i=1;i<=n;i++){
            cin>>a[i];
            v.push_back(a[i]);
        }
        for(ll j=1;j<=m;j++){
            cin>>b[j];
        }
        dfs(1);
        if(f==1){
            cout<<"Yes"<<endl;
            for(auto i:ans){
                cout<<i<<" ";
            }
            cout<<endl;
        }else{
            cout<<"No"<<endl;
        }
    }    
}