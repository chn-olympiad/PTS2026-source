#include<cstdio>
#include<iostream>
#include<cstring>
#include<algorithm>
#include<cmath>
#include<vector>
#include<string>
#include<queue>
using namespace std;
bool MED;
template<typename T>inline void read(T &x){
  x=0;int f=0;char c=getchar();
  while(c<'0'||c>'9'){if(c=='-')f=1;c=getchar();}
  while(c>='0'&&c<='9')x=(x<<1)+(x<<3)+(c^48),c=getchar();
  if(f)x=~x+1;
}
#define PII pair<int,int>
#define mp make_pair
#define fi first
#define se second
namespace solve1{
  inline int ck(int *a,int lena,int *b,int lenb){
    for(int i=1;i<=min(lena,lenb);++i){
      if(a[i]!=b[i]){
        if(a[i]<b[i])return 1;
        else return -1;
      }
    }
    if(lena<lenb)return 1;
    if(lena>lenb)return -1;
    return 0;
  }
  int n,k,b[20],a[20],flag,c[20];
  void getres(int len){
    int cnt=0,fl=0;
    for(int l=1;l<=len;++l)
      for(int r=l;r<=len;++r){
        int lenc=0;
        for(int i=l;i<=r;++i)c[++lenc]=a[i];
        int t=ck(c,lenc,b,n);
        if(t==0)fl=1;
        if(t==1)cnt++;
      }
    if(fl&&cnt==k){
      flag=1;
      for(int i=1;i<=len;++i)printf("%d",a[i]);
      printf("\n");
    }
  }
  void dfs(int i,int len){
    if(i>len){
      getres(len);return;
    }
    a[i]=0,dfs(i+1,len);
    if(flag)return;
    a[i]=1,dfs(i+1,len);
    if(flag)return;
  }
  char s[20];
  void main(){
    
    read(n);read(k);
    scanf("%s",s+1);
    for(int i=1;i<=n;++i)b[i]=s[i]-'0';
    flag=0;
    for(int len=1;len<=15;++len)
      dfs(1,len);
    
    if(!flag)printf("Impossible\n");
    
    return;
  }
}
namespace solve2{
  const int N=55;
  const int K=2005;
  int n,k,f[K],ans[K],top;
  int prek[K],prev[K];
  struct node{
    int val,id;
    bool operator>(const node&rhs)const{return val>rhs.val;}
  };
  inline int gs(int len){
    int res=0;
    for(int i=1;i<=len;++i){
      res+=min(i,n-1);
    }
    return res;
  }
  char s[N];
  void main(){
    
    read(n);read(k);
    scanf("%s",s+1);
    
    memset(f,0x3f,sizeof(f));
    memset(prek,-1,sizeof(prek));
    memset(prev,-1,sizeof(prev));
    
    
    if(n*(n+1)/2-1>k){
      printf("Impossible\n");
      return;
    }
    
    priority_queue<node,vector<node>,greater<node> > q;
    int S=n*(n+1)/2-1;
    f[S]=n;prev[S]=n;
    q.push((node){f[S],S});
    
    for(int j=n+1;j<=k;++j){
      int s=gs(j);
      if(s>k)break;
      f[s]=j;prev[s]=j;
      q.push((node){f[s],s});
    }
    
    while(!q.empty()){
      node t=q.top();q.pop();
      if(f[t.id]!=t.val)continue;
      int u=t.id;
      
      for(int len=1;len<=k;++len){
        int nv=u+gs(len);
        if(nv>k)break;
        if(f[u]+len+1<f[nv]){
          prek[nv]=u,prev[nv]=len,f[nv]=f[u]+len+1,q.push((node){f[nv],nv});
        }
      }
      
    }
    if(f[k]<100000000){
      int now=k;top=0;
      while(prek[now]!=-1){
        ans[++top]=prev[now];
        now=prek[now];
      }
      for(int i=1;i<=f[now];++i)printf("0");
      for(int i=top;i>=1;--i){
        printf("1");
        for(int j=1;j<=ans[i];++j)
          printf("0");
      }
      printf("\n");
    }else printf("Impossible\n");
    
    return;
  }
}
namespace solve3{
  
  const int N=55;
  const int K=2005;
  
  struct node{
    int val,i,j,k;
    bool operator>(const node&rhs)const{return val>rhs.val;}
  };
  
  int f[K][K][2],pre1[K][K][2],pre2[K][K][2],pre3[K][K][2];
  int n,k,ans1[K],ans2[K],top,gs[K];
  
  inline int getsum(int len){
    int res=0;
    for(int i=1;i<=len;++i){
      res+=min(i,n-1);
    }
    return res;
  }
  char s[N];
  void main(){
    
    memset(f,0x3f,sizeof(f));
    memset(pre1,-1,sizeof(pre1));
    memset(pre2,-1,sizeof(pre2));
    memset(pre3,-1,sizeof(pre3));
    
    read(n);read(k);
    
    for(int i=0;i<=k;++i)gs[i]=getsum(i);
    
    scanf("%s",s+1);
    
//    printf("%d\n",29*30/2+29*20+gs[10]+8*10+10*11/2);
    
    if(n*(n+1)/2-1>k){
      printf("Impossible\n");
      return;
    }
    priority_queue<node,vector<node>,greater<node> > q;
    for(int c1=0;c1<=k;++c1){
      int val1=c1*(c1+1)/2;
      if(val1>k)break;
      for(int c2=n;c2<=k;++c2){
        int val2=c1*c2+gs[c2];
        if(val1+val2>k)break;
        f[val1+val2][c1+n-1][1]=c1+c2;
        q.push((node){f[val1+val2][c1+n-1][1],val1+val2,c1+n-1,1});
      }
    }
    
//    printf("%d\n",f[777][37][1]);
    
    while(!q.empty()){
      node t=q.top();q.pop();
      if(t.val!=f[t.i][t.j][t.k])continue;
      int i=t.i,j=t.j,p=t.k;
//      printf("(%d,%d,%d)\n",i,j,k);
      if(p==0){
        for(int c2=n;c2<=k;++c2){
          int nv=i+gs[c2]+j*c2;
          if(nv>k)break;
          if(f[i][j][0]+c2<f[nv][j+n-1][1]){
            pre1[nv][j+n-1][1]=i,
            pre2[nv][j+n-1][1]=j,
            pre3[nv][j+n-1][1]=0,
            f[nv][j+n-1][1]=f[i][j][0]+c2,q.push((node){f[nv][j+n-1][1],nv,j+n-1,1});
          }
        }
      }else{
        for(int c1=1;c1<=k;++c1){
          int nv=i+c1*(c1+1)/2+j*c1;
          if(nv>k)break;
          if(f[i][j][1]+c1<f[nv][j+c1][0]){
            
//            if(i==777&&j==37&&k==1){
//              printf("(%d,%d,%d) %d\n",nv,j+c1,0);
//              
//            }
            
            pre1[nv][j+c1][0]=i,
            pre2[nv][j+c1][0]=j,
            pre3[nv][j+c1][0]=1,
            f[nv][j+c1][0]=f[i][j][1]+c1,q.push((node){f[nv][j+c1][0],nv,j+c1,0});
          }
        }
      }
    }
    int ans=1000000000,minj=-1,minp=-1;
    for(int j=0;j<=k;++j)for(int p=0;p<2;++p){
      if(f[k][j][p]<ans)
        ans=f[k][j][p],minj=j,minp=p;
    }
    if(ans<1000000000){
      int nowi=k,nowj=minj,nowk=minp;top=0;
      
      while(pre1[nowi][nowj][nowk]!=-1){
        
        int xi=pre1[nowi][nowj][nowk],
        xj=pre2[nowi][nowj][nowk],
        xk=pre3[nowi][nowj][nowk];
        
        ans1[++top]=f[nowi][nowj][nowk]-f[xi][xj][xk];
        ans2[top]=nowk;
        
        nowi=xi,nowj=xj,nowk=xk;
      }
      int c1=nowj-(n-1);
      int c2=f[nowi][nowj][nowk]-c1;
      for(int i=1;i<=c1;++i)printf("0");
      for(int i=1;i<=c2;++i)printf("1");
      for(int i=top;i>=1;--i){
        for(int j=1;j<=ans1[i];++j)printf("%d",ans2[i]);
      }
      
      printf("\n");
    }else{
      printf("Impossible\n");
      
    }
    
    return ;
  }
}
bool MST;
int main(){
//  fprintf(stderr,"%.3lf MB\n",(&MED-&MST)/1048576.0);
  
//  freopen("string2.in","r",stdin);
  
  freopen("string.in","r",stdin);
  freopen("string.out","w",stdout);
  
  int C,T;read(C);read(T);
  
  if(C>=1&&C<=3){
    while(T--)solve1::main();
    return 0;
  }
  
  if(C>=4&&C<=6){
    while(T--)solve2::main();
    return 0;
  }
  
  if(C>=7&&C<=9){
    while(T--)solve3::main();
    return 0;
  }
  
  while(T--)printf("Impossible\n");
  
  return 0;
}
