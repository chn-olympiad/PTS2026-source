#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define fr(a,b,c) for(int a = (b);a <= (c);a ++)
#define ep emplace
#define eb emplace_back
using namespace std;
const int N = 200000;
int C,n,u,v,m,d[N],dpt[N],Fa[20][N];
vector<int> e[N];
void workA();void work2();
void sch(int u,int fa){
  dpt[u] = dpt[fa] + 1,Fa[0][u] = fa;
  fr(i,1,19) Fa[i][u] = Fa[i - 1][Fa[i - 1][u]];
  for(auto v : e[u]) if(v != fa) sch(v,u);
}
int lca(int x,int y){
  if(dpt[x] < dpt[y]) swap(x,y);
  for(int i = 19;~i;i --) if(dpt[Fa[i][x]] >= dpt[y]) x = Fa[i][x];
  if(x == y) return x;
  for(int i = 19;~i;i --) if(Fa[i][x] != Fa[i][y]) x = Fa[i][x],y = Fa[i][y];
  return Fa[0][x];
}
int main(){
  cin.tie(0)->sync_with_stdio(0);
  freopen("industry.in","r",stdin);
  freopen("industry.out","w",stdout);
  cin >> C >> n;
  fr(i,1,n - 1) cin >> u >> v,d[u] ++,d[v] ++,e[u].eb(v),e[v].eb(u);
  sch(1,0);
  cin >> m;
  if(C == 1) workA();
  else if(C == 2) work2();
  return 0;
}
void workA(){
  int flwrt,s,t,ox,oy,r;
  fr(i,1,n) if(d[i] == n - 1) flwrt = i;
  fr(i,1,m){
    cin >> s >> t >> ox >> oy >> r;
    int ans = 0;
    if(s == t) ans = 1;
    else if(!ox && !oy){
      if(s == flwrt && r >= 2 || s != flwrt && (t == flwrt && r >= 2 || t != flwrt && r >= 3)) ans = 1;
      else ans = 0;
    }
    else if(ox && oy){
      if(s == flwrt || t == flwrt) ans = 2 + 2 * (r >= 2);
      else ans = 3 + 4 * (r >= 2) + 2 * (r >= 3);
    }
    else if(ox){
      if(s == flwrt || t == flwrt) ans = 1 + (r >= 2);
      else ans = 1 + (r >= 2) + (r >= 3);
    }
    else{
      if(s == flwrt || t == flwrt) ans = 1 + (r >= 2);
      else ans = 1 + (r >= 2) + (r >= 3);
    }
    printf("%d\n",ans);
  }
}
void work2(){
  int s,t,ox,oy,r;
  fr(i,1,m){
    cin >> s >> t >> ox >> oy >> r;
    if(!ox && !oy) printf("%d\n",s == t);
    else if(ox == oy) printf("%d\n",dpt[s] + dpt[t] - 2 * dpt[lca(s,t)] + 1);
    else printf("1\n");
  }
}