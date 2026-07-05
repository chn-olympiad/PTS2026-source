#include<cstdio>
#include<iostream>
#include<cstring>
#include<algorithm>
#include<cmath>
#include<vector>
using namespace std;
bool MED;
template<typename T>inline void read(T &x){
  x=0;int f=0;char c=getchar();
  while(c<'0'||c>'9'){if(c=='-')f=1;c=getchar();}
  while(c>='0'&&c<='9')x=(x<<1)+(x<<3)+(c^48),c=getchar();
  if(f)x=~x+1;
}
namespace solve1{
  int a[20],b[20],lena,lenb,p[20];
  int c[100],hd,tl,ans[20];
  int flag;
  void getres(){
    hd=20,tl=19;
    for(int i=1;i<=lena;++i)c[++tl]=a[i];
    int fl=1;
    
    for(int i=1;i<=lena-lenb;++i){
      if(p[i]==1){
        int x=c[hd];hd++;int y=c[hd];hd++;
        c[++tl]=x^y;
      }else{
        int x=c[tl];tl--;int y=c[tl];tl--;
        c[--hd]=x^y;
      }
    }
    
    for(int i=1,j=hd;i<=lenb;++i,++j)
      if(c[j]!=b[i])fl=0;
    if(fl){
      flag=1;
      for(int i=1;i<=lena-lenb;++i)
        ans[i]=p[i];
    }
  }
  
  void dfs(int i){
    if(i>lena-lenb){
      getres();
      return;
    }
    
    p[i]=1,dfs(i+1);
    if(flag)return;
    p[i]=2,dfs(i+1);
  }
  
  void main(){
    read(lena);read(lenb);
    for(int i=1;i<=lena;++i)read(a[i]);
    for(int i=1;i<=lenb;++i)read(b[i]);
    
    flag=0;dfs(1);
    
    if(!flag)printf("No\n");
    else{
      printf("Yes\n");
      for(int i=1;i<=lena-lenb;++i)
        printf("%d ",ans[i]);
      printf("\n");
    }
    return ;
  }
}
namespace solve2{
  const int N=305;
  int lena,lenb,a[N],b[N];
  void main(){
    int vala=0,valb=0;
    read(lena);read(lenb);
    for(int i=1;i<=lena;++i){
      read(a[i]);
      vala^=a[i];
    }
    
    for(int i=1;i<=lenb;++i){
      read(b[i]);
      valb^=b[i];
    }
    
    if(lena==lenb){
      int fl=0;
      
      for(int i=1;i<=lena;++i)
        if(a[i]!=b[i])fl=1;
      if(fl)printf("No\n");
      else printf("Yes\n\n");
      
      return;
    }
    
    if(vala!=valb){
      printf("No\n");
    }else{
      printf("Yes\n");
      for(int i=1;i<=lena-lenb;++i)
        printf("1 ");
      printf("\n");
    }
    
    return;
  }
}
bool MST;
int main(){
//  fprintf(stderr,"%.3lf MB\n",(&MED-&MST)/1048576.0);
  
//  freopen("night3.in","r",stdin);
  
  freopen("night.in","r",stdin);
  freopen("night.out","w",stdout);
  
  int C,T;read(C);read(T);
  
  if(C>=1&&C<=2){
    while(T--)solve1::main();
    return 0;
  }
  
  
  while(T--)solve2::main();
  
  return 0;
}
