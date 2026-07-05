#include<bits/stdc++.h>
using namespace std;
#define int long long
int c,t;
int n,k,fl;
string s;
void tr(int len){
  for(int x=0;x<(1<<len);x++){
    string c="",tmp="";
    for(int i=0;i<len;i++){
        if(x&(1<<i))c.push_back('0');
        else c.push_back('1');
    }
    int cnt=0,f=0;
    for(int l=0;l<len;l++){
        tmp="";
        for(int r=l;r<len;r++){
            tmp.push_back(c[r]);
            if(tmp<s)++cnt;
            if(tmp==s)f=1;
            if(cnt>k)break;
        }
        if(cnt>k)break;
    }
    if(f&&cnt==k){
        cout<<c<<endl;fl=1;break;
    }
  }
}
signed main(){
  //string a="11",b="101";
  //if(a>b)cout<<"????"<<endl;
  freopen("string.in","r",stdin);
  freopen("string.out","w",stdout);
  scanf("%lld%lld",&c,&t);
  while(t--){
    scanf("%lld%lld",&n,&k);
    cin>>s;
    fl=0;
    for(int i=1;i<=15;i++){
      tr(i);
      if(fl)break;
      fl=0;
    }
    if(!fl)printf("Impossible\n");
  }
  return 0;
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/

