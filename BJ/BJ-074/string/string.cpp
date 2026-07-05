#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,t,n,k;
string s,ans;
bool check(string t){
    bool pd=0;
    int cnt=0;
    for(int i=0;i<t.size();i++){
        for(int j=i;j<t.size();j++){
            string tmp=t.substr(i,j-i+1);
            if(tmp==s)pd=1;
            else if(tmp<s)cnt++;
        }
    }
    return pd&&cnt==k;
}
void dfs(string t){
    if(check(t)){
        if(ans=="Impossible"||ans.size()>t.size())ans=t;
        return;
    }
    if(t.size()==15)return;
    dfs(t+"0");
    dfs(t+"1");
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    cin>>c>>t;
    while(t--){
        cin>>n>>k>>s;
        if(c<=3){
            ans="Impossible";
            dfs("");
            cout<<ans<<"\n";
        }
        else{
            k-=(n+1)*n/2-1;
            if(k<0||n==1&&k!=0){
                cout<<"Impossible\n";
                continue;
            }
            ans="";
            for(int k2=k;k2>=0;k2-=n-1,s+="0"){
                k=k2;
                string tmp=s;
                while(k){
                    tmp+="1";
                    for(int i=n-1;i>=1;i--){
                        if(k>=i*(i+1)/2){
                            for(int j=1;j<=i;j++)tmp+="0";
                            k-=i*(i+1)/2;
                            break;
                        }
                    }
                }
                if(ans==""||tmp.size()<ans.size())ans=tmp;
            }
            cout<<ans<<"\n";
        }
    }
    return 0;
}
