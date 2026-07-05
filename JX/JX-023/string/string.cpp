#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,n,k;
char s[1000005];
char t[1000005];
int comp(int l,int r){
  int i,j;
  for (i=l,j=1;;i++,j++){
    if (j>n&&i>r)return -1;
    if (j>n)return 0;
    if (i>r)return 1;
    if (t[i]<s[j])return 1;
    if (t[i]>s[j])return 0;
  }
}
void solve(){
  cin>>n>>k;
  for (int i=1;i<=n;i++){
    cin>>s[i];s[i]-='0';
  }
  if (c<=3){
    for (int len=n;len<=15;len++){
      for (int i=0;i<(1<<len);i++){
	for (int j=0;j<len;j++){
	  t[j+1]=(i>>j)&1;
	}
	int cnt=0,flag=0;
	for (int j=1;j<=len;j++){
	  for (int k=j;k<=len;k++){
	    if (comp(j,k)==1)cnt++;
	    if (comp(j,k)==-1)flag=1;
	  }
	}
	if (cnt==k&&flag){
	  for (int j=1;j<=len;j++){
	    cout<<(int)t[j];
	  }
	  cout<<"\n";
	  return;
	}
      }
    }
  }
  cout<<"Impossible\n";
}
signed main(){
  freopen("string.in","r",stdin);
  freopen("string.out","w",stdout);
  int t;cin>>c>>t;
  while (t--)solve();
  return 0;
}
