#include<bits/stdc++.h>
using namespace std;
int c,n,k,T,mi;
string s,t,an;
bool inline check(int x,int sz){
  int sm=0,eq=0;
  for(int i=0;i<sz;i++)
  for(int j=i;j<sz;j++){
  string t="";
  for(int k=i;k<=j;k++)if(x&(1<<k))t+="1";else t+="0";
  if(t==s)eq++;
  if(t<s)sm++;
  }
  return (eq>0)&&(sm==k);
}
int inline gt(int k){
  int ans=0;
  int bg=min(n-1,(int)2*(int)sqrt(k));
  for(int i=bg;i>=2;i--)
  {while(k>=i*(i-1)/2){k-=i*(i-1)/2;ans+=i;}}//t+="1";for(int j=1;j<i;j++)t+="0";
  return ans;
}
int inline dis(string t,string s){
  int sm=0;
  for(int i=0;i<t.size();i++){
  string ck="";
  for(int j=i;j<t.size();j++){
  ck+=t[j];
  if(ck<s)sm++;
  }
  }

  return sm;
}
int main(){
  freopen("string.in","r",stdin);
  freopen("string.out","w",stdout);
  ios::sync_with_stdio(false);cin.tie(0);
  cin>>c>>T;
  while(T--){
  cin>>n>>k>>s;
  if(c>=1&&c<=3){
  int ans=-1,xx=0;
  for(int x=n;x<=15;x++){
  for(int i=0;i<(1<<x);i++)
  if(check(i,x)){ans=i;xx=x;break;}if(ans!=-1)break;}
  if(ans==-1){cout<<"Impossible\n";continue;}
  for(int i=0;i<xx;i++)if(ans&(1<<i))cout<<1;else cout<<0;
  cout<<"\n";
  continue;
  }
  if(c>=4&&c<=6){
  t=s;
  k-=(n*(n+1)/2-1);int id=0,ans=114514;
  for(int i=0;i<=k/(n-1);i++)
  {if(i+gt(k-i*(n-1))<ans)ans=i+gt(k-i*(n-1)),id=i;}
  for(int i=1;i<=id;i++)t+="0";
  k-=id*(n-1);
  for(int i=k;i>=2;i--)
  {while(k>=i*(i-1)/2){k-=i*(i-1)/2;ans+=i;t+="1";for(int j=1;j<i;j++)t+="0";}}
  if(k!=0)cout<<"Impossible\n";
  else cout<<t<<"\n";
  continue;
  }
  string tt="";int op=0;mi=114514;
  for(int i=0;i<=25;i++){
  for(int x=1;x<=11;x++)
  if(i+n+x<mi)
  for(int j=0;j<(1<<x);j++){
  t=tt;
  t+=s;
  for(int z=0;z<x;z++)
  if(j&(1<<z))t+="1";
  else t+="0";
  if(dis(t,s)==k){if(i+n+x<mi)mi=i+n+x,an=t;op=1;break;}
  }
  tt+="0";
  }
  if(mi==114514)cout<<"Impossible\n";
  else
  cout<<an<<"\n";
  }
}
