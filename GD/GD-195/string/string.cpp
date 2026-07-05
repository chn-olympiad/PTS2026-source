#include<bits/stdc++.h>
using namespace std;

const int N=205;
int n,k,a[N],b[N],sum[605],f[2005],lst[2005],r[2005],ans[605];
bool check(int len){
  for(int i=1;i+n-1<=len;i++){
    bool flag=1;
    for(int j=1;j<=n;j++) flag&=(a[j]==b[i+j-1]);
    if(flag) return 1;
  }
  return 0;
}
bool check1(int l,int r){
  int len=r-l+1;
  if(len<n){
    for(int i=1;i<=len;i++){
      if(b[l+i-1]>a[i]) return 0;
      if(b[l+i-1]<a[i]) return 1;
    }
    return 1;
  }
  else{
    for(int i=1;i<=n;i++){
      if(b[l+i-1]>a[i]) return 0;
      if(b[l+i-1]<a[i]) return 1;
    }
    return 0;
  }
}
void solve(){
  cin>>n>>k;
  for(int i=1;i<=n;i++){
    char c;cin>>c;
    a[i]=c-'0';
  }
  for(int i=n;i<=15;i++){
    for(int st=0;st<(1<<i);st++){
      for(int j=1;j<=i;j++) b[j]=st>>(j-1)&1;
      if(!check(i)) continue;
      int cnt=0;
      for(int j=1;j<=i;j++) for(int k=j;k<=i;k++){
        cnt+=check1(j,k);
      }
      if(cnt==k){
        for(int j=1;j<=i;j++) cout<<b[j];
        cout<<endl;
        return;
      }
    }
  }
  cout<<"Impossible\n";
}
void solve2(){
  cin>>n>>k;
  for(int i=1;i<=n;i++){
    char c;cin>>c;
    a[i]=c-'0';
  }
  int lim=1;
  for(int i=1;i<=600;i++){
    for(int j=1;j<=min(i,n-1);j++) sum[i]+=i-j+1;
    if(sum[i]<=k) r[sum[i]]=i,lim=i;
    // cout<<sum[i]<<' ';
  }
  // cout<<endl;
  //wanquanbeibao youyigexianzhi meiju
  if(sum[n]>k){
    cout<<"Impossible\n";
    return;
  }
  for(int i=n;i<=lim;i++){
    int m=k-sum[i];
    for(int j=0;j<=m;j++) f[j]=1e9;
    f[0]=0;
    for(int j=0;j<=m;j++) 
      for(int o=1;o<=lim;o++){
        if(j<sum[o]) break;
        if(f[j]>f[j-sum[o]]+o+1){
          f[j]=f[j-sum[o]]+o+1;
          lst[j]=o;
        }
      }
    ans[i]=f[m];
  }
  ans[0]=1e9;
  int id=0;
  for(int i=n;i<=lim;i++) if(ans[id]+id>ans[i]+i) id=i;
  int m=k-sum[id];
  for(int j=0;j<=m;j++) f[j]=1e9;
  f[0]=0;
  for(int j=0;j<=m;j++) 
    for(int o=1;o<=lim;o++){
      if(j<sum[o]) break;
      if(f[j]>f[j-sum[o]]+o+1){
        f[j]=f[j-sum[o]]+o+1;
        lst[j]=o;
      }
    }
  for(int i=1;i<=id;i++) cout<<0;
  while(m){
    cout<<1;
    for(int i=1;i<=lst[m];i++) cout<<0;
    m-=sum[lst[m]];
  }
  cout<<endl;
}
void clear(){
  for(int i=1;i<=600;i++) sum[i]=0;
}
int main(){
  cin.tie(0)->ios::sync_with_stdio(0);
  freopen("string.in","r",stdin);
  freopen("string.out","w",stdout);
  int C,T;cin>>C>>T;
  while(T--){
    if(C<=3) solve();
    else solve2();
    clear();
  }
  return 0;
}