#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll Mod=998244353,N=5005;
int n,k,fl;
string s;
void dfs(int x,int cnt,string ss){
if(!fl)return;
if(x>cnt){
        bool fl1=0;
        int fl2=0;
        for(int i=1;i<=cnt;i++){
            for(int j=i+1;j<=cnt;j++){
    string sss="";
    for(int k=i;k<=j;k++){
        sss+=ss[k];
    }
    if(sss==s)fl1=1;
    if(sss<s){
        fl2++;
    }
            }
        }
        if(fl1&&fl2==k){
            fl=0;
            cout<<ss<<"\n";
        }
        return;
}
for(int i=0;i<=1;i++){
    dfs(x+1,cnt,ss+(char(i+'0')));
}
}
signed main(){
   freopen("string.in","r",stdin);
   freopen("string.out","w",stdout);
int c,t;
cin>>c>>t;
while(t--){
cin>>n>>k;
fl=1;
cin>>s;
s=" "+s;
int cnt=1;
while(fl){
    dfs(1,cnt," ");
    cnt++;
if(cnt>20){cout<<"Impossible"<<"\n";
break;
}
}
}return 0;
}
