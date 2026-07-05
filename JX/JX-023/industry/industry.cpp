//reimu and marisa are researching a strange industry system.

//difficult.

//It is so hard to code 32pts.

//Can 100+100+16+45 + 40+15+4 + 100+2+32 be rk7?

//Two hours left.Now 100+0+0.

#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,n;
int u[1000005],v[1000005];
vector<int> e[1000005];
int height[1000005];
vector<int> ne[1000005];
void Subtask1(int N){
  int q;cin>>q;
  while (q--){
    int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
    if (s==N&&t==N){
      cout<<"1\n";
    }
    else if (s==N||t==N){
      vector<int> X,Y;
      X.push_back(s);
      if (ox==1)X.push_back(t);
      Y.push_back(t);
      if (oy==1)Y.push_back(s);
      int cnt=0;
      for (int i:X){
	for (int j:Y){
	  if (i==j)cnt++;
	  if (i!=j&&r>=2)cnt++;
	}
      }
      cout<<cnt<<"\n";
    }
    else{
      vector<int> X,Y;
      X.push_back(s);
      if (ox==1)X.push_back(t),X.push_back(N);
      Y.push_back(t);
      if (oy==1)Y.push_back(s),Y.push_back(N);
      int cnt=0;
      for (int i:X){
	for (int j:Y){
	  if (i==j)cnt++;
	  else if (i==N||j==N){
	    if (r>=2)cnt++;
	  }
	  else if (r>=3)cnt++;
	  
	}
      }
      cout<<cnt<<"\n";
    }
  }
}
void dfs(int i){
  int U,V;
  if (i<=n-1)U=u[i],V=v[i];
  else if (i<=2*n-2)U=v[i-n+1],V=u[i-n+1];
  else U=i-2*n+2,V=0;
  height[i]=1;
  for (int j:e[U]){
    int p=0,id=0;
    if (U==u[j])p=v[j],id=j+n-1;
    else p=u[j],id=j;
    if (p==V)continue;
    ne[i].push_back(id);
    if (!height[id])dfs(id);
    height[i]=max(height[i],height[id]+1);
  }
}
vector<int> block[1000005];
int rk[1000005],now;
bool cmp(int a,int b){
  return rk[a]<rk[b];
}
bool cmpb(int a,int b){
  return ne[a].size()>ne[b].size();
}
void merge_sort(vector<int> &b,int l,int r,int m){
  if (l==r)return;
  int mid=(l+r)/2;
  merge_sort(b,l,mid,m);
  merge_sort(b,mid+1,r,m);
  vector<int> a;
  for (int i=l;i<=r;i++)a.push_back(b[i]);
  int i=l,j=mid+1;
  for (int k=l;k<=r;k++){
    if (i==mid+1)b[k]=a[j-l],j++;
    else if (j==r+1)b[k]=a[i-l],i++;
    else if (rk[ne[a[i-l]][m]]<=rk[ne[a[j-l]][m]])b[k]=a[i-l],i++;
    else b[k]=a[j-l],j++;
  }
}
bool equal(int a,int b){
  if (ne[a].size()!=ne[b].size())return 0;
  int n=ne[a].size();
  for (int i=0;i<n;i++){
    if (rk[ne[a][i]]!=rk[ne[b][i]])return 0;
  }
  return 1;
}
void SORT(vector<int> &b){
  if (!b.size())return;
  sort(b.begin(),b.end(),cmpb);
  for (int i:b){
    sort(ne[i].begin(),ne[i].end(),cmp);
  }
  
  int n=b.size(),m=ne[b[0]].size()-1,p=-1;
  for (;m>=0;m--){
    while (p+1<n&&ne[b[p+1]].size()>m)p++;
    merge_sort(b,0,p,m);
  }
  //It has been sorted,decreasing.

  reverse(b.begin(),b.end());
  rk[b[0]]=--now;
  for (int i=1;i<n;i++){
    if (equal(b[i],b[i-1]))rk[b[i]]=now;
    else rk[b[i]]=--now;
  }
}
int ans[1000005];
map<pair<int,int>,int> mp;

struct Graph{
  int h[1000005],e[1000005],ne[1000005],idx;
  void add(int u,int v){
    e[++idx]=v;
    ne[idx]=h[u];
    h[u]=idx;
  }
  
}G;
int st[1000005][20],dep[1000005];
void dfs_tree(int u,int fa){
  dep[u]=dep[fa]+1;st[u][0]=fa;
  for (int i=1;i<=19;i++)st[u][i]=st[st[u][i-1]][i-1];
  for (int i=G.h[u];i;i=G.ne[i]){
    int v=G.e[i];if (v==fa)continue;
    dfs_tree(v,u);
  }
}
int lca(int u,int v){
  if (dep[u]<dep[v])swap(u,v);
  for (int i=19;i>=0;i--){
    if (dep[st[u][i]]>=dep[v])u=st[u][i];
  }
  if (u==v)return u;
  for (int i=19;i>=0;i--){
    if (st[u][i]!=st[v][i])u=st[u][i],v=st[v][i];
  }
  return st[u][0];
}
int dist(int u,int v){
  return dep[u]+dep[v]-2*dep[lca(u,v)];
}
int FA[1000005];
void DFS_ans(int s,int fa){
  FA[s]=fa;
  for (int i=G.h[s];i;i=G.ne[i]){
    int t=G.e[i];
    if (t==fa)continue;
    DFS_ans(t,s);
  }
}
void solve(){
  cin>>n;
  for (int i=1;i<n;i++){
    cin>>u[i]>>v[i];
    G.add(u[i],v[i]);
    G.add(v[i],u[i]);
    mp[{u[i],v[i]}]=i;
    mp[{v[i],u[i]}]=i+n-1;
    e[u[i]].push_back(i);e[v[i]].push_back(i);
  }
  dfs_tree(1,0);
  
  for (int i=1;i<=n;i++){
    if (e[i].size()==n-1){
      Subtask1(i);return;
    }
  }
  if (n<=100000){//if it is O(n^2),replace it by if n<=2000.
    for (int i=1;i<=3*n-2;i++){
      if (!height[i])dfs(i);
      block[height[i]].push_back(i);
    }
    for (int i=1;i<=n;i++){
      SORT(block[i]);
    }
  }
  for (int i=1;i<=n;i++){
    ans[i]=1e18;
    for (int j:e[i]){
      int k,id;
      if (i==u[j])k=v[j],id=j+n-1;
      else k=u[j],id=j;
      ans[i]=min(ans[i],rk[id]);
    }
  }
  int q;cin>>q;
  while (q--){
    int s,t,ox,oy,r;
    cin>>s>>t>>ox>>oy>>r;
    if (r==1){
      if (ox==1&&oy==1){
	cout<<dist(s,t)+1<<"\n";
      }
      else if (ox==0&&oy==0&&s!=t)cout<<"0\n";
      else cout<<"1\n";
    }
    else if (r==2){
      int id=mp[{t,s}];
      if (id==0)cout<<"0\n";
      else if (rk[id]==ans[s])cout<<"1\n";
      else cout<<"0\n";
    }
    else{
      if (s==t){
	cout<<"1\n";
	continue;
      }
      DFS_ans(s,0);
      int res=rk[mp[{t,FA[t]}]],cnt=2;
      for (int i=1;i<=n;i++){
	if (i==s||i==t)continue;
	if (rk[mp[{i,FA[i]}]]<res)++cnt;
      }
      if (cnt<=r)cout<<"1\n";
      else cout<<"0\n";
    }
  }
}
signed main(){
  freopen("industry.in","r",stdin);
  freopen("industry.out","w",stdout);
  
  cin>>c;
  solve();
  return 0;
}
