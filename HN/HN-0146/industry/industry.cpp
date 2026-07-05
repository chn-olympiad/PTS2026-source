#include<bits/stdc++.h>

using namespace std;
using ll=long long;

const int kMaxN=1e5+100,L=17,kMN=2010;

int C,n,m,z,cnT,st[kMaxN][L],de[kMaxN],er[kMaxN],cnt[kMaxN],v[kMN][kMN],ans[kMN][kMN],ha[kMN];
vector<int>e[kMaxN],o[kMaxN];

void dfs(int x){
  for(int i=1;i<L;i++){
    st[x][i]=st[st[x][i-1]][i-1];
  }
  for(int i:e[x]){
    if(i!=st[x][0]){
      de[i]=de[x]+1,st[i][0]=x,dfs(i);
    }
  }
}

int Fi(int x,int k){
  for(;k;x=st[x][er[k&-k]],k^=k&-k);
  return x;
}

int LCA(int x,int y){
de[x]<de[y]&&(swap(x,y),0);
  if((x=Fi(x,de[x]-de[y]))==y){
    return y;
  }else{
    for(int i=L-1;i>=0;i--){
      st[x][i]!=st[y][i]&&(x=st[x][i],y=st[y][i]);
    }
    return st[x][0];
  }
}

bool cmp(int x,int y){
  for(int i=1;i<=min(cnt[x],cnt[y]);i++){
    if(v[x][i]<v[y][i]){
      return 0;
    }
    if(v[x][i]>v[y][i]){
      return 1;
    }
  }
  return cnt[x]>cnt[y];
}

void DFS(int x,int f){
  vector<int>O;
  for(int i:e[x]){
    if(i!=f){
      DFS(i,x),O.clear();
      for(int j=0;j<o[x].size();j++){
        if(cmp(o[x][j],i)){
          O.push_back(o[x][j]);
        }else{
          O.push_back(i);
          for(int k=j;k<o[x].size();k++){
            O.push_back(o[x][k]);
          }
          break;
        }
      }
      if(O.size()==o[x].size()){
        O.push_back(i);
      }
      o[x]=O;
    }
  }
  v[x][cnt[x]=1]=1;
  for(int i:o[x]){
    for(int j=1;j<=cnt[i];j++){
      v[x][++cnt[x]]=1+v[i][j];
    }
  }
}

void DFS1(int x,int f){
for(int i=1;i<=n;i++){
  ha[i]=i;
}
sort(ha+1,ha+n+1,[](int x,int y){return cmp(x,y);});
for(int i=1,j=1;i<=n;i++){
  i>1&&(j+=cmp(ha[i-1],ha[i])),ans[x][ha[i]]=j;
}
for(int I:e[x]){
  if(I!=f){
    v[x][cnt[x]=1]=1;
  for(int k:o[x]){
    if(k!=I){
    for(int j=1;j<=cnt[k];j++){
      v[x][++cnt[x]]=1+v[k][j];
    }}
  }
  vector<int>O;
  o[I].clear();
  for(int i:e[I]){
      O.clear();
      for(int j=0;j<o[I].size();j++){
        if(cmp(o[I][j],i)){
          O.push_back(o[I][j]);
        }else{
          O.push_back(i);
          for(int k=j;k<o[I].size();k++){
            O.push_back(o[I][k]);
          }
          break;
        }
      }
      if(O.size()==o[I].size()){
        O.push_back(i);
      }
      o[I]=O;
  }
  v[I][cnt[I]=1]=1;
  for(int i:o[I]){
    for(int j=1;j<=cnt[i];j++){
      v[I][++cnt[I]]=1+v[i][j];
    }
  }
    DFS1(I,x);
  o[I].clear();
  for(int i:e[I]){
    if(i!=x){
      O.clear();
      for(int j=0;j<o[I].size();j++){
        if(cmp(o[I][j],i)){
          O.push_back(o[I][j]);
        }else{
          O.push_back(i);
          for(int k=j;k<o[I].size();k++){
            O.push_back(o[I][k]);
          }
          break;
        }
      }
      if(O.size()==o[I].size()){
        O.push_back(i);
      }
      o[I]=O;
    }
  }
  v[I][cnt[I]=1]=1;
  for(int i:o[I]){
    for(int j=1;j<=cnt[i];j++){
      v[I][++cnt[I]]=1+v[i][j];
    }
  }
  }
}
}

int main(){
  freopen("industry.in","r",stdin);
  freopen("industry.out","w",stdout);
  ios::sync_with_stdio(0),cin.tie(0);
  cin>>C>>n;
  for(int i=1,u,v;i<n;i++){
    cin>>u>>v,e[u].push_back(v),e[v].push_back(u);
  }
  cin>>m;
  if(C==1){
    for(int i=1;i<=n;i++){
      if(e[i].size()+1==n){
        z=i;
      }
    }
    for(int i=1,s,t,o,O,r;i<=m;i++){
      cin>>s>>t>>o>>O>>r;
      vector<int>a,b;
      a.push_back(s),b.push_back(t);
      if(o){
        s!=t&&(a.push_back(t),0),s!=z&&t!=z&&s!=t&&(a.push_back(z),0);
      }
      if(O){
        s!=t&&(b.push_back(s),0),s!=z&&t!=z&&s!=t&&(b.push_back(z),0);
      }
      cnT=0;
      for(int i:a){
        for(int j:b){
          cnT+=(i==j?1:(i==z?2:(j==z?2:3)))<=r;
        }
      }
      cout<<cnT<<'\n';
    }
  }
  if(C==2){
    for(int i=1;i<L;i++){
      er[1<<i]=i;
    }
    dfs(1);
    for(int i=1,s,t,o,O,r;i<=m;i++){
      cin>>s>>t>>o>>O>>r;
      if(!o&&!O){
        cout<<(s==t)<<'\n';
      }else if(!o||!O){
        cout<<1<<'\n';
      }else{
        cout<<de[s]+de[t]-2*de[LCA(s,t)]+1<<'\n';
      }
    }
  }
  if(5<=C&&C<=8){
    DFS(1,0),DFS1(1,0);
    for(int i=1,s,t,o,O,r;i<=m;i++){
      cin>>s>>t>>o>>O>>r;
      cout<<(ans[s][t]<=r)<<'\n';
    }
  }
  return 0;
}