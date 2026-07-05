#include<bits/stdc++.h>
using namespace std;
const int N=250;
int c,t,n,m,a[N+5],b[N+5],l,r,d[2*N+5];
bool inline solve(int x){
   l=N,r=N+n-1;
   for(int i=l;i<=r;i++)d[i]=a[i-l+1];
   for(int i=0;i<n-m;i++)
   if(x&(1<<i)){d[l-1]=d[r]^d[r-1];r-=2;l--;}
   else{d[r+1]=d[l]^d[l+1];l+=2;r++;}
   for(int i=l;i<=r;i++)
   if(d[i]!=b[i-l+1])return 0;
   return 1;
}
int main(){
  freopen("night.in","r",stdin);
  freopen("night.out","w",stdout);
  ios::sync_with_stdio(false);cin.tie(0);
  cin>>c>>t;
  while(t--){
  cin>>n>>m;
  for(int i=1;i<=n;i++)cin>>a[i];
  for(int i=1;i<=m;i++)cin>>b[i];
  if(n==1){if(a[1]==b[1])cout<<"Yes\n\n";else cout<<"No\n";continue;}
  else if(m==1){int sum=0;for(int i=1;i<=n;i++)sum^=a[i];
  if(sum!=b[1])cout<<"No\n";
  else {cout<<"Yes\n";
  for(int i=1;i<=n-m;i++)cout<<1<<" ";
  cout<<"\n";
  }
  continue;
  }
  int ans=-1;
  for(int i=0;i<(1<<n-m);i++)
  if(solve(i)){ans=i;break;}
  if(ans==-1){cout<<"No\n";continue;}
  else cout<<"Yes\n";
  for(int i=0;i<n-m;i++)if(ans&(1<<i))cout<<2<<" ";else cout<<1<<" ";
  cout<<"\n";
  }
}
