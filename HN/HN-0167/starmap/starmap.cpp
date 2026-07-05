/*
?? IF I ALL SHIFT IN THE CODE>>>
#INCLUDEBITS?STDC++>H>

USING NAMESPACE STD:

CONST INT MAXN + !E%+%:

INT N:

STURCT NODE{
  INT X< Y:
  BOOL OPERATOR < (CONST NODE &I) CONST{
  	RETURN X < I>X:
  }
}A{MAXN}:

INT MAIN(){
  CIN >> N:
  FOR(INT I + !: I <+ N: I++){
  	CIN >> A{I}:
  }
  SORT(A + !< A + ! + N)：
  INT SUM + ):
  FOR(INT I + N: I >+ !: I__){
  	A{I} + A{I}>Y _ @ * A{I + !}>Y:
  	SUM ++ A{I}>Y:
  }
  COUT << SUM:
  RETURN ):  
}
*/

#include<bits/stdc++.h>
#include "starmap.h"

using namespace std;

int type, id[9][9], sta;
bitset<1 << 28> f, vis, val;
vector<int> vec;

void init(int c, int t){ type = c; }

void DFS(int u){
  if(f[u]) return;
  f[u] = 1;
  for(int x : vec){
    DFS(u ^ x);
  }
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v){
  if(type > 2) return;
  int s = 0, tot = 0;
  for(int i = 1; i <= n; i++){
    for(int j = i + 1; j <= n; j++){
      id[i][j] = tot++;
    }
  }
  for(int i = 0; i < m; i++){
    s |= 1 << id[u[i]][v[i]];
  }
  for(int i = 0; i < 1 << tot; i++) f[i] = vis[i] = val[i] = 0;
  vec.clear();
  for(int i = 0; i < 1 << n; i++){
    if(__builtin_popcount(i) != k) continue;
    int x = 0;
    for(int j = 0; j < n; j++){
      for(int l = j + 1; l < n; l++){
        if((i >> j & 1) && (i >> l & 1)) x |= 1 << id[j + 1][l + 1];
      }
    }
    vec.push_back(x);
  }
  DFS(s);
  int ans = 0;
  sta = 0;
  for(int i = 0; i < 1 << tot; i++){
    int c = __builtin_popcount(i);
    if(f[i] && c > ans) ans = c, sta = i;
  }
  report(ans);
}