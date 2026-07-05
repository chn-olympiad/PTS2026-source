#include<bits/stdc++.h>
using namespace std;
int n,t,k;
string s,ans,f;
void dfs(int x,int y,int z){
    if(ans!="Impossible"){
        return;
    }
    if(x+n>z&&y==0){
        return;
    }
    if(x>=z){
        if(!y){
            return;
        }
        int cnt=0;
        for(int l=0;l<z;l++){
            for(int r=l;r<z;r++){
                string str=f.substr(l,r-l+1);
                if(str<s){
                    cnt++;
                }
            }
        }
        if(cnt==k){
            ans=f;
        }
        return;
    }
    if(!y){
        for(int i=x,j=0;j<n;i++,j++){
            f[i]=s[j];
        }
        dfs(x+n,1,z);
    }
    f[x]='0';
    dfs(x+1,y,z);
    f[x]='1';
    dfs(x+1,y,z);
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>t>>t;
    while(t--){
        cin>>n>>k;
        cin>>s;
        if(n<=15){
            ans="Impossible";
            for(int i=n;i<=15;i++){
                f="";
                for(int j=1;j<=i;j++){
                    f+='1';
                }
                dfs(0,0,i);
                if(ans!="Impossible"){
                    break;
                }
            }
            cout<<ans<<'\n';
        }
    }
    return 0;
}
