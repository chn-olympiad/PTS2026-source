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
int T,n,m,a[N],b[N];
void print(int l,int r,int m){
  cout<<"Yes\n";
  int fl=0;
  while(l+r!=1){
    fl^=1;
    if(!fl){
      for(int i=1;i<=r/2;i++)cout<<2<<' ';
      l+=r/2,r%=2;
    }else{
      for(int i=1;i<=l/2;i++)cout<<1<<' ';
      r+=l/2,l%=2;
    }
  }
  int x=0;
  if(r)swap(x,m);
  while(x+m!=1){
    fl^=1;
    if(!fl){
      for(int i=1;i<=m/2;i++)cout<<2<<' ';
      x+=m/2,m%=2;
    }else{
      for(int i=1;i<=x/2;i++)cout<<1<<' ';
      m+=x/2,x%=2;
    }
  }
  cout<<'\n';
  return;
}
int q[1005],head,tail;
void solve(){
  cin<<n<<m;
  int ch=0;
  for(int i=1;i<=n;i++)cin<<a[i],ch^=a[i];
  for(int i=1;i<=m;i++)cin<<b[i],ch^=b[i];
  if(ch)return cout<<"No\n",void();
  if(m==1){
    int s=0;
    for(int i=1;i<=n;i++)s^=a[i];
    if(s!=b[1])return cout<<"No\n",void();
    cout<<"Yes\n";
    for(int i=1;i<=n-m;i++)cout<<1<<' ';cout<<'\n';
    return;
  }
  if(m==2){
    for(int i=1;i<=n;i++)for(int j=i;j<=n;j++){
	int l=i-1,r=n-j,m=j-i+1,fl=0;
	if(!l&&!r)continue;
	while(l+r!=1){
	  fl^=1;
	  if(!fl)l+=r/2,r%=2;
	  else r+=l/2,l%=2;
	  if(l==1&&r==1){fl=-1;break;}
	}
	if(fl==-1)continue;
	int x=0;
	while(m+x!=1){
	  fl^=1;
	  if(!fl)x+=m/2,m%=2;
	  else m+=x/2,x%=2;
	  if(x==1&&m==1){fl=-1;break;}
	}
	if(fl==-1)continue;
	ch=0;
	for(int k=i;k<=j;k++)ch^=a[k];
	if((l==1&&m==1)||(r==1&&x==1)){
	  if(ch!=b[2])continue;
	  return print(i-1,n-j,j-i+1);
	}else{
	  if(ch!=b[1])continue;
	  return print(i-1,n-j,j-i+1);
	}
      }
    return cout<<"No\n",void();
  }
  if(n<=16){
    int t=n-m;
    for(int S=0;S<(1<<t);S++){
      head=300,tail=299;
      for(int i=1;i<=n;i++)q[++tail]=a[i];
      for(int i=0;i<t;i++)if(S>>i&1)q[--head]=q[tail]^q[tail-1],tail-=2;else q[++tail]=q[head]^q[head+1],head+=2;
      bool flag=0;
      for(int i=1;i<=m;i++)flag|=q[head+i-1]!=b[i];
      if(!flag){
	cout<<"Yes\n";
	for(int i=0;i<t;i++)cout<<1+(S>>i&1)<<' ';
	cout<<'\n';
	return;
      }
    }
    cout<<"No\n";
    return;
  }
  return cout<<"Yes\n",void();
}
signed main(){
  freopen("night.in","r",stdin),freopen("night.out","w",stdout);
  cin<<T<<T;
  int total=0;
  while(T--)solve();
  return 0;
}
