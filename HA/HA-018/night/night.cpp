#include<bits/stdc++.h>

using namespace std;

int test_id;

int n,m;
vector<int> a,b;

struct basis{
  int c[31];
  basis(){
    memset(c,0,sizeof c);
  }

  void ins(int x){
    for(int i=30; i>=0; i--){
      if(x>>i&1){
        if(c[i]){
          x^=c[i];
          continue;
        }
        c[i]=x;
        return ;
      }
    }
  }

  int query(int x){
    for(int i=30; i>=0; i--){
      if(x>>i&1){
        x^=c[i];
      }
    }
    return x==0;
  }
};

vector<int> op;
int flag;
void dfs(vector<int> A,vector<int> B){
  if(A.size()==B.size()){
    int fg=0;
    for(int i=0; i<B.size(); i++){
      if(A[i]!=B[i]) fg=1;
    }
    if(!fg){
      flag=1;
      cout<<"Yes\n";
      for(auto p:op) cout<<p<<' ';
      cout<<'\n';
      return ;
    }
    return ;
  }
  int u=(A[0]^A[1]);
  auto nxt=A;
  nxt.erase(nxt.begin());
  nxt.erase(nxt.begin());
  nxt.emplace_back(u);
  op.emplace_back(1);
  dfs(nxt,B);
  op.pop_back();
  if(flag) return ;
  nxt=A;
  u=(A[A.size()-2]^A.back());
  nxt.pop_back();
  nxt.pop_back();
  nxt.insert(nxt.begin(),u);
  op.emplace_back(2);
  dfs(nxt,B);
  op.pop_back();
}

void solve(){
  cin>>n>>m;
  a=vector<int>(n);
  b=vector<int>(m);
  for(int i=0; i<n; i++) cin>>a[i];
  for(int i=0; i<m; i++) cin>>b[i];
  if(n<=16){
    flag=0;
    op.clear();
    dfs(a,b);
    if(!flag){
      cout<<"No\n";
    }
    return ;
  }

  if(m==1){
    int ans=0;
    for(int i=0; i<n; i++){
      ans^=a[i];
    }
    if(ans==b[0]){
      cout<<"Yes\n";
      for(int i=1; i<n; i++){
        cout<<1<<' ';
      }
      cout<<'\n';
    }
    else{
      cout<<"No\n";
    }
    return ;
  }
  basis B;
  int X=0,Y=0;
  for(auto p:a) B.ins(p),X^=p;
  for(auto p:b){
    Y^=p;
    if(B.query(p)==0){
      cout<<"No\n";
      return ;
    }
  }

  if(X!=Y){
    cout<<"No\n";
    return ;
  }

  cout<<"Yes\n";
  for(int i=1; i<=n-m; i++){
    cout<<1<<' ';
  }
  cout<<'\n';
}

int main(){

  freopen("night.in","r",stdin); freopen("night.out","w",stdout);

  cin.tie(0),cout.tie(0)->sync_with_stdio(false);

  int T;
  cin>>test_id>>T;
  while(T--){
    solve();
  }

  return 0;
}
