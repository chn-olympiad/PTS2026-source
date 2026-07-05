#include<bits/stdc++.h>

using namespace std;
using E=long long;
const E mod=998244353;

int n;
E ans;
vector<int> sz,len,siz;
vector<vector<int>> ver;
vector<vector<E>> f;
vector<E> pv,inv;

vector<E> merge(const vector<E> &a,const vector<E> &b){
  vector<E> nxt(a.size()+b.size()-1);
  for(int i=0; i<a.size(); i++){
    for(int j=0; j<b.size(); j++){
      nxt[i+j]=(nxt[i+j]+a[i]*b[j])%mod;
    }
  }
  return nxt;
}

void solve(int u,int l,int r,vector<E> now){
  if(l>r) return ;
  if(l==r){
    for(int i=0; i<now.size(); i++){
      for(int j=0; j<f[ver[u][l]].size(); j++){
        E t=inv[i+j]*now[i]%mod*f[ver[u][l]][j]%mod*j;
        pv[ver[u][l]]=(pv[ver[u][l]]+t)%mod;
        f[u][j+1]=(f[u][j+1]+t)%mod;
      }
    }
    return ;
  }
  int tot=0;
  for(int i=l; i<=r; i++){
    tot+=sz[ver[u][i]];
  }
  int cnt=0,mid=-1;
  for(int i=l; i<=r; i++){
    cnt+=sz[ver[u][i]];
    if(cnt*2>=tot){
      mid=i;
      break;
    }
  }
  if(mid==-1||mid==r){
    mid=r-1;
  }
  vector<E> b(1,1);
  for(int i=mid+1; i<=r; i++){
    b=merge(b,f[ver[u][i]]);
  }
  solve(u,l,mid,merge(now,b));
  b=vector<E>(1,1);
  for(int i=l; i<=mid; i++){
    b=merge(b,f[ver[u][i]]);
  }
  solve(u,mid+1,r,merge(b,now));
}

void dfs(int u,int fa){
  for(int i=0; i<ver[u].size(); i++){
    if(ver[u][i]==fa){
      ver[u].erase(ver[u].begin()+i);
      break;
    }
  }
  sz[u]=siz[u]=1;
  for(auto p:ver[u]){
    dfs(p,u);
    siz[u]+=siz[p];
    sz[u]=max(sz[u],sz[p]+1);
  }
  f[u]=vector<E>(sz[u]+1);
  if(!ver[u].size()){
    f[u][1]=1;
  }
  else{
    sort(ver[u].begin(),ver[u].end(),[&](int x,int y){ return sz[x]<sz[y]; });
    solve(u,0,int(ver[u].size())-1,vector<E>(1,1));
    for(auto p:ver[u]){
      ans=(ans+(mod+1-pv[p])*siz[p])%mod;
      vector<E>().swap(f[p]);
      //cerr<<"at "<<p<<' '<<pv[p]<<endl;
    }
  }
}

void solve(){
  cin>>n;
  ans=0;
  inv=pv=vector<E>(n+1);
  sz=siz=vector<int>(n+1);
  f=vector<vector<E>>(n+1);
  ver=vector<vector<int>>(n+1);
  inv[1]=1;
  for(int i=2; i<=n; i++){
    inv[i]=(mod-mod/i)*inv[mod%i]%mod;
  }
  for(int i=1; i<n; i++){
    int x,y;
    cin>>x>>y;
    ver[x].emplace_back(y);
    ver[y].emplace_back(x);
  }
  dfs(1,0);
  ans=(ans%mod+mod)%mod;
  cout<<ans<<'\n';
}

int main(){

  freopen("recollector.in","r",stdin); freopen("recollector.out","w",stdout);

  cin.tie(0),cout.tie(0)->sync_with_stdio(false);

  int test_id,T;
  cin>>test_id>>T;
  while(T--) solve();

  return 0;
}
