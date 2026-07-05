#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int len=20;
ll c,t,n,k,ans=16;
bool f;
int a[len],tmp[len];
string str;
ll check(int dep){
    ll res=0,ck=0;
    for(int i=1;i<dep;i++){
        for(int j=0;i+j<dep&&j<str.size();j++){
            if(tmp[i+j]<str[j]-'0'){
                res+=dep-i;break;
            }
            else if(tmp[i+j]>str[j]-'0'){
                res+=j;break;
            }
            if(j==str.size()-1) res+=j,ck=1;
            else if(i+j==dep-1) res+=j+1;
        }
    }
    if(ck) return res;
    else return -1;
}
void dfs(int dep){
    if(dep-1>=ans) return;
    if(dep-1>=n){
        int cnt=check(dep);
        if(cnt==k){
            f=1;
            ans=dep-1;
            for(int i=1;i<dep;i++){
                a[i]=tmp[i];
            }
        }
    }
    tmp[dep]=0;
    dfs(dep+1);
    tmp[dep]=1;
    dfs(dep+1);
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    while(t--){
        f=0,ans=16;
        cin>>n>>k>>str;
        dfs(1);
        if(f){
            for(int i=1;i<=ans;i++) cout<<a[i];
            cout<<'\n';
        }
        else cout<<"Impossible\n";
    }
    return 0;
}
