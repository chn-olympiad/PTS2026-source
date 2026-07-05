#include<bits/stdc++.h>
#define int unsigned long long
using namespace std;
const int M=998244353,G=3,inv=(M+1)/G;
inline int ksm(int a,int b){
  int ans=1;
  while (b){
    if (b&1)ans=(ans*a)%M;
    b>>=1;a=(a*a)%M;
  }
  return ans;
}
int N,l,r[10005];
int Inv[10005];
void init(int n){
  N=n,l=log2(N);
  for (int i=0;i<N;i++){
    r[i]=(r[i>>1]>>1)|((i&1)<<(l-1));
  }
  for (int i=0;i<=10000;i++){
    Inv[i]=ksm(i,M-2);
  }
}
void ntt(int *A,int type){
  for (int i=0;i<N;i++){
    if (r[i]>i)swap(A[i],A[r[i]]);
  }
  for (int mid=1;mid<N;mid<<=1){
    int pn=ksm(type==1?G:inv,(M-1)/(mid<<1));
    for (int j=0;j<N;j+=(mid<<1)){
      int p=1;
      for (int k=0;k<mid;k++){
	int x=A[j+k],y=A[j+k+mid]*p%M;
	A[j+k]=(x+y)%M;
	A[j+k+mid]=(x-y+M)%M;
	p=(p*pn)%M;
      }
    }
  }
}

int n;
int siz[1000005],ans;
int ff[5005],f[5005][8192],g[8192],h[5005][8192];
vector<int> e[5005];
vector<int> p;
void cdq(int l,int r){
  if (l==r)return;
  int mid=(l+r)/2;
  for (int i=0;i<N;i++){
    g[i]=1;
    for (int j=l;j<=mid;j++)g[i]*=f[p[j]][i],g[i]%=M;
  }
  for (int j=mid+1;j<=r;j++){
    for (int i=0;i<N;i++){
      h[p[j]][i]*=g[i];h[p[j]][i]%=M;
    }
  }
  for (int i=0;i<N;i++){
    g[i]=1;
    for (int j=mid+1;j<=r;j++){
      g[i]*=f[p[j]][i];g[i]%=M;
    }
  }
  for (int j=l;j<=mid;j++){
    for (int i=0;i<N;i++){
      h[p[j]][i]*=g[i];h[p[j]][i]%=M;
    }
  }
  cdq(l,mid);cdq(mid+1,r);
}
void dfs(int u,int fa){
  ff[u]=fa;
  siz[u]=1;
  for (int v:e[u]){
    if (v==fa)continue;
    dfs(v,u);siz[u]+=siz[v];
  }
  if (siz[u]==1){
    for (int j=0;j<N;j++)f[u][j]=0;
    f[u][1]=1;
  }
  else{
    for (int j=0;j<N;j++)f[u][j]=0;
    p.clear();
    for (int v:e[u]){
      if (v==fa)continue;
      ntt(f[v],1);
      p.push_back(v);
      for (int j=0;j<N;j++)h[v][j]=1;
    }
    int m=p.size();
    cdq(0,m-1);
    for (int v:e[u]){
      if (v==fa)continue;
      ntt(h[v],-1);
      for (int i=0;i<N;i++){
	h[v][i]=h[v][i]*ksm(N,M-2)%M;
      }
      int temp=0;
      ntt(f[v],-1);
      for (int i=0;i<N;i++){
	f[v][i]=f[v][i]*ksm(N,M-2)%M;
      }
      int P=0;
      for (int i=1;i<N;i++){
	if (!f[v][i-1])continue;
	for (int j=0;j<N;j++){
	  if (!h[v][j])continue;
	  int temp=h[v][j]*(i-1)%M*f[v][i-1]%M*Inv[j+i-1]%M;
	  f[u][i]+=temp;
	  f[u][i]%=M;
	  P+=temp;
	  P%=M;
	}
      }
      ans+=(1-P+M)%M*siz[v]%M;
      ans%=M;
    }
    
  }
}
void solve(){
  cin>>n;
  if (n==1){
    cout<<"0\n";
    return;
  }
  for (int i=1;i<=n;i++)e[i].clear();
  ans=0;
  for (int i=1;i<n;i++){
    int u,v;cin>>u>>v;
    e[u].push_back(v),e[v].push_back(u);
  }
  dfs(1,0);
  cout<<ans<<"\n";
}

signed main(){
  freopen("recollector.in","r",stdin);
  freopen("recollector.out","w",stdout);
  ios::sync_with_stdio(0);
  cin.tie(0);
  int c,t;cin>>c>>t;
  if (c<=2)init(16);
  else if (c<=5)init(32);
  else if (c<=10)init(512);
  else if (c<=16)init(2048);
  else init(8192);
  while (t--)solve();
  
  //reimu & marisa
  return 0;
}
