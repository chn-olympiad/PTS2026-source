#include<bits/stdc++.h>
using namespace std;
const int N=205;
int c,t;
int n,k;
string s,res;
int main(){
  ios::sync_with_stdio(false);
  cin.tie(nullptr);cout.tie(nullptr);
  freopen("string.in","r",stdin);
  freopen("string.out","w",stdout);
  cin>>c>>t;
  while(t--){
    cin>>n>>k>>s;
    res="";
    for(int len=n;len<=15;len++){
      for(int S=0;S<(1<<len);S++){
        string now="";
        for(int i=0;i<len;i++) now+='0'+((S>>i)&1);
        bool flag=false;
        for(int i=0;i+n-1<len;i++) if(now.substr(i,n)==s) flag=true;
        int cnt=0;
        for(int l=0;l<len;l++)
          for(int leng=1;l+leng-1<len;leng++)
            if(now.substr(l,leng)<s) cnt++;
        if(cnt==k){
          res=now;
          len=114514;
          break;
        }
      }
    }
    if(res=="") cout<<"Impossible\n";
    else cout<<res<<'\n';
  }
  return 0;
}
