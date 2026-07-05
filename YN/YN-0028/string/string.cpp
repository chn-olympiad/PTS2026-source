#include<bits/stdc++.h>
using namespace std;

int n,k;
string s;
string ans="a";
int ji(string s1){//ji shu
    int cnt=0;
    for(int i=0;i<s1.size();i++){
        for(int j=0;j<=i;j++){
            string zi;//zi chuang
            for(int k=j;k<=i;k++){
                zi+=s1[k];
            }
            if(zi<s)    cnt++;
        }
    }

    return cnt;
}
void dfs(string ss){
   // cout<<ans;
    if(ss.size()>15)    return;
    if(ans!="a"&&ss.size()>ans.size())  return ;
    if(ji(ss)==k){
        if(ans=="a") ans=ss;
        if(ans.size()>=ss.size())  ans=ss;
    }
    //if(ss.size()<=15){
        string h;
        h=ss+'0';
            dfs(h);
        h=ss+'1';
            dfs(h);
        h='0'+ss;
            dfs(h);
        h='1'+ss;
            dfs(h);

   // }
    return;
}
int main(){
    //ios::sync_with_stdio(0);
   // cin.tie(0);cout.tie(0);
    freopen("strin.in","r",stdin);
    freopen("string.out","w",stdout);
    int C,T;
    cin>>C>>T;
    while(T--){
        cin>>n>>k;
        cin>>s;
        if(s=="0"){
            cout<<"Impossible"<<"\n";
        }
        else{
        //cout<<h.size()<<"\n";
            dfs(s);
          //  return 0;
            cout<<ans<<"\n";
            ans="a";
        }

    }
    return 0;
}










