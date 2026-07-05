#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll N=1010;
ll ans;
string s,t;
bool chk(string &a,string &b){
    for(int i=0;i<a.size()&&i<b.size();i++)
        if(a[i]!=b[i]) return a[i]<b[i];
    return a.size()<b.size();
}
int main(){
    ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    freopen("chk.in","r",stdin);
    cin>>s>>t;
    for(int i=0;i<s.size();i++){
        for(int j=i;j<s.size();j++){
            string p=s.substr(i,j-i+1);
            if(chk(p,t)) ans++;
        }
    }
    cout<<ans;
    return 0;
}