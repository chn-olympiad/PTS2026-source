#include<bits/stdc++.h>
using namespace std;
int type,t,n,m,a[255],b[255];
namespace subtask1_2{
  int q[755];
  void solve(){
    for(int s=0;s<1<<(n-m);s++){
      int l=n+1,r=2*n;
      for(int i=1;i<=n;i++)q[n+i]=a[i];
      for(int i=0;i<n-m;i++){
        if(s>>i&1)q[++r]=q[l]^q[l+1],l+=2;
        else q[--l]=q[r]^q[r-1],r-=2;
      }
      for(int i=l;i<=r;i++)if(q[i]!=b[i-l+1])goto tag;
      puts("Yes");
      for(int i=0;i<n-m;i++)cout<<(s>>i&1?1:2)<<' ';
      puts("");
      return;
      tag:;
    }
    puts("No");
  }
}
namespace subtask3{
  void solve(){
    for(int i=1;i<=n;i++)b[1]^=a[i];
    if(b[1])puts("No");
    else{
      puts("Yes");
      for(int i=0;i<n-m;i++)cout<<1<<' ';
      puts("");
    }
  }
}
namespace subtask4_6{ 
  void solve(){
    if(m==1){
      subtask3::solve();
      return;
    }
    for(int i=1;i<=n;i++)a[i]^=a[i-1];
    if(a[n]^b[1]^b[2]){
      puts("No");
      return;
    }
    int x=0,y=0,z=0;
    for(int i=1;i<=n;i++){
      for(int j=i;j<=n;j++){
        int l=i-1,mid=j-i+1,r=n-j;
        if(!(a[j]^a[i-1]^b[1])&&((((l-r)%3+3)%3==1&&mid%3==2)||(((l-r)%3+3)%3==2&&mid%3==1)))x=l,y=mid,z=r;
        if(!(a[j]^a[i-1]^b[2])&&((((l-r)%3+3)%3==1&&mid%3==1)||(((l-r)%3+3)%3==2&&mid%3==2)))x=l,y=mid,z=r;
      }
    }
    bool d=((x-z)%3+3)%3==1;
    if(!x&&!y&&!z){
      puts("No");
      return;
    }
    puts("Yes");
    while(x+z>1){
      if(x>=2)cout<<"1 ",x-=2,z++;
      else cout<<"2 ",z-=2,x++;
    }
    if(d)x=0,z=y;
    else x=y,z=0;
    while(x+z>1){
      if(x>=2)cout<<"1 ",x-=2,z++;
      else cout<<"2 ",z-=2,x++;
    }
    puts("");
  }
}
namespace subtask7_11{
  void solve(){
    if(m>5){
      puts("No");
      return;
    }
    n-=3,m-=3;
    for(int i=1;i<=n;i++)a[i]=a[i+3];
    for(int i=1;i<=m;i++)b[i]=b[i+3];
    for(int i=1;i<=n;i++)a[i]^=a[i-1];
    if(m==0){
      puts("No");
      return;
    }
    if(m==1){
      if((a[n]^b[1])||n%3!=1){
        puts("No");
        return;
      }
      for(int i=1;i<=n/3;i++)cout<<"2 2 1 ";
      puts("");
    }
    if(m==2){
      if(a[n]^b[1]^b[2]){
        puts("No");
        return;
      }
      int p=0,x,z;
      for(int i=1;i<=n;i++)if(a[i]==b[1]&&i%3==1&&(n-i)%3==1)p=i;
      if(!p){
        puts("No");
        return;
      }
      puts("Yes");
      for(int i=1;i<=(n-p)/2;i++)cout<<"2 ";
      if((n-p)&1)cout<<"1 2 ";
      x=0,z=p;
      while(x+z>1){
        if(x>=2)cout<<"1 ",x-=2,z++;
        else cout<<"2 ",z-=2,x++;
      }
      x=(n-p)/2,z=0;
      while(x+z>1){
        if(x>=2)cout<<"1 ",x-=2,z++;
        else cout<<"2 ",z-=2,x++;
      }
      puts("");
    }
  }
}
int main(){
  freopen("night.in","r",stdin);
  freopen("night.out","w",stdout);
  cin>>type>>t;
  while(t--){
    cin>>n>>m;
    for(int i=1;i<=n;i++)cin>>a[i];
    for(int i=1;i<=m;i++)cin>>b[i];
    if(type<=2)subtask1_2::solve();
    else if(type==3)subtask3::solve();
    else if(type>=4&&type<=6)subtask4_6::solve();
    else if(type>=7&&type<=11)subtask7_11::solve();
  }
  return 0;
}
