#include<bits/stdc++.h>
typedef long long ll;
typedef double db;
using namespace std;
const signed N=200005;
// #
istream&operator<<(istream& input,int& n){
  n=0;
  char c=getchar();
  bool m=0;
  while(!isdigit(c))m^=c=='-',c=getchar();
  while(isdigit(c))n=(n<<1)+(n<<3)+(c^48),c=getchar();
  if(m)n=-n;
  return input;
}
template<typename T>istream&operator<<(istream& input,T& n){return input>>n,input;}
int ID,T,n,k;
string s;
int F(int l,int n){
  int ans=0;
  for(int i=1;i<=min(n-1,l);i++)ans+=l-i+1;
  return ans;
}
void solve(){
  cin<<n<<k<<s;
  if(ID<=3){
    int x=0;
    for(int i=n-1;~i;i--)x=x<<1|(s[i]=='1');
    for(int len=n;len<=15;len++){
      for(int S=0;S<(1<<len);S++){
	bool fl=0;
	for(int i=0;i<=len-n;i++)if(((S>>i)&x)==x){fl=1;break;}
	if(!fl)continue;
        int sum=0;
	for(int l=0;l<len;l++)for(int r=l;r<len;r++){
	    int flag=0;
	    for(int i=1;i<=min(n,r-l+1);i++){
	      int a=S>>(l+i-1)&1,b=x>>(i-1)&1;
	      if(a<b){flag=1;break;}
	      if(a>b){flag=-1;break;}
	    }
	    if(flag==-1)continue;
	    if(flag==1)sum++;
	    else if(r-l+1<n)sum++;
	  }
	if(sum==k){
	  for(int i=0;i<len;i++)cout<<(S>>i&1);cout<<'\n';
	  return;
	}
      }
    }
    cout<<"Impossible\n";
    return;
  }
  if(ID<=6){
    int ans=0,mx=0x3f3f3f3f,ppp=-1,nwk=k;
    //
    for(int p=1;p<=10;p++){
      int l=n;k=nwk;
      while(F(l+p,n)<=k)l++;
      k-=F(l,n);
      if(k<0)continue;
      ans=l;
      while(k){
	ans++;
	l=1;
	while(F(l+1,n)<=k)l++;
	k-=F(l,n);
	ans+=l;
      }
      if(ans<mx)mx=ans,ppp=p;
    }
    if(ppp<0)return cout<<"Impossible\n",void();
    int l=n;k=nwk;
    while(F(l+ppp,n)<=k)l++;
    k-=F(l,n);
    for(int i=1;i<=l;i++)cout<<0;
    while(k){
      ans++;
      l=1;
      cout<<1;
      while(F(l+1,n)<=k)l++;
      k-=F(l,n);
      for(int i=1;i<=l;i++)cout<<0;
    }
    cout<<'\n';
    return;
  }
}
signed main(){
  freopen("string.in","r",stdin),freopen("string.out","w",stdout);
  cin<<ID<<T;
  while(T--)solve();
  return 0;
}
