#include<bits/stdc++.h>
using namespace std;
int t,n,k;
string s,ans;
int o;
bool flag;
void dfs(int a,int b,string x){
    if(flag) return ;
    if(a>0){
        dfs(a-1,b,"0"+x);
        dfs(a-1,b,"1"+x);
    }else if(b>0){
        dfs(a,b-1,x+"0");
        dfs(a,b-1,x+"1");
    }else{
        int cnt=0;
        for(int l=0;l<x.size();l++){
            for(int r=l;r<x.size();r++){
                string c=x.substr(l,r-l+1);
                if(c<s){
                    cnt++;
                }
            }
        }
        if(cnt==k){
            cout<<x<<"\n";
            flag=1;
        }
        return ;
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>o>>t;
    while(t--){
        cin>>n>>k>>s;
        flag=0;
        for(int i=0;(i<=15-s.size())&&(!flag);i++){
            for(int l=0;(l<=i)&&(!flag);l++){
                int r=i-l;
                dfs(l,r,s);
            }
        }
        if(!flag){
            cout<<"Impossible\n";
        }
    }
    return 0;
}

