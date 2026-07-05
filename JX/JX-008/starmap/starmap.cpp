#include "starmap.h"
#include<iostream>
#include<algorithm>
#include<random>
#include<time.h>
using namespace std;
mt19937 rd(time(0));
const signed N=200005;
void init(int c,int t){
  return;
}
int n,k,a[550][550],inx[N],iny[N],inz[N],tot;
int ansx[550][550],x[550][550],ans,b[N],nwx[550][550],nw;
int Energy(){
  int sum=0;
  for(int i=1;i<=n;i++)for(int j=1;j<i;j++)sum+=x[i][j];
  if(sum>ans){
    ans=sum;
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)ansx[i][j]=x[i][j];
  }
  return sum;
}
void sa(){
  double T=3000;
  for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)nwx[i][j]=ansx[i][j];
  nw=ans;
  while(T>0.0001){
    shuffle(b+1,b+n+1,rd);
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)x[i][j]=nwx[i][j];
    for(int i=1;i<=k;i++)for(int j=1;j<i;j++){x[b[i]][b[j]]^=1,x[b[j]][b[i]]^=1;}
    double E=Energy();
    if(E>nw||exp(-(double)(nw-E)/T)>rd()/4294967296.0){
      nw=E;
      for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)nwx[i][j]=x[i][j];
    }
    T=T*0.993;
  }
  return;
}
void starmap(int inn, int m, int ink, int p, std::vector<int> u,std::vector<int> v){
  k=ink;
  n=inn;
  for(int i=1;i<=n;i++)b[i]=i;
  if(k==3){
    for(int i=0;i<m;i++)a[u[i]][v[i]]=a[v[i]][u[i]]=1;
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)for(int k=1;k<=n;k++){
	  if(i==j||j==k||i==k)continue;
	  if(!a[i][j]&&!a[j][k]&&!a[k][i])++tot,inx[tot]=i,iny[tot]=j,inz[tot]=k,a[i][j]=a[j][i]=a[i][k]=a[k][i]=a[j][k]=a[k][j]=1;
	}
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)for(int k=1;k<=n;k++){
	  if(i==j||j==k||i==k)continue;
	  if(a[i][j]+a[j][i]+a[i][k]+a[k][i]+a[k][j]+a[j][k]==2)++tot,inx[tot]=i,iny[tot]=j,inz[tot]=k,a[i][j]^=1,a[j][i]^=1,a[i][k]^=1,a[k][i]^=1,a[j][k]^=1,a[k][j]^=1;
	}
    int sum=0;
    for(int i=1;i<=n;i++)for(int j=1;j<i;j++)if(a[i][j])sum++;
    cerr<<sum<<'\n';
    report(sum);
    vector<int> nw;
    while(!nw.empty())nw.pop_back();
    nw.push_back(0);
    nw.push_back(0);
    nw.push_back(0);
    for(int i=1;i<=tot;i++){
      nw[0]=inx[i],nw[1]=iny[i],nw[2]=inz[i];
      invert(nw);
    }
    return;
  }else if(n<=18){
    for(int i=0;i<m;i++)a[u[i]][v[i]]=a[v[i]][u[i]]=1;
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)x[i][j]=a[i][j];
    ans=0;
    Energy();
    for(int T=1;T<=500;T++)sa();
    report(ans);
    return;
  }else{
    for(int i=0;i<m;i++)a[u[i]][v[i]]=a[v[i]][u[i]]=1;
    int sum=0;
    for(int i=1;i<=n;i++)for(int j=1;j<i;j++)sum+=!a[i][j];
    report(n*(n-1)/2-sum%k);
  }
  return;
}
