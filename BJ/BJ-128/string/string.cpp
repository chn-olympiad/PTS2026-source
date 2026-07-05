#include<bits/stdc++.h>
using namespace std;
int n,k;
string s,ans;
bool chk(string w){
    int len=w.size(),cnt=0;
    bool flag=0;
    for(int i=0;i<len;i++){
        string tmp="";
        for(int j=i;j<len;j++){
            tmp+=w[j];
            if(tmp==s){
                flag=1;
            }
            if(tmp<s) cnt++;
        }
    }
    if(flag==1&&cnt==k) return 1;
    return 0;
}
void dfs(string cur){
    if(chk(cur)){
        if(cur.size()<ans.size()){
            ans=cur;
        }
    }
    if(cur.size()>=ans.size()) return ;
    dfs(cur+'0');
    dfs(cur+'1');
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int C,T;
    cin>>C>>T;
    while(T--){
        cin>>n>>k;
        cin>>s;
        ans="";
        for(int i=1;i<=16;i++) ans+='a';
        dfs("");
        if(ans.size()==16) cout<<"Impossible"<<endl;
        else cout<<ans<<endl;
    }
    return 0;
}
