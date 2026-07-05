#include"perm.h"
#include<bits/stdc++.h>

using namespace std;

const int N = 3e4 + 10;

void init(int c, int t){
  return ;
}

int vis[N], a[N], aa[N], z[N], b[110][110], p[110], id[110], idx[110], c, t, n;

vector<int> perm(int n){
  vector<int> v;
  for(int i = 1; i <= n; i++){
    v.push_back(n), vis[i - 1] = 0, p[i - 1] = 0;
  }
  int l = 0, r = n - 1;
  while(l < r){
    int mid = (l + r) >> 1;
    if(query(l, mid) > 0) r = mid - 1;
    else l = mid + 1;
  } l++;
  if(n <= 100){
    for(int i = 0; i < n; i++){
      for(int j = i + 1; j < n; j++){
        b[i][j] = query(i, j);
      }
    }
    v[0] = b[1][n - 1], v[n - 1] = b[0][n - 2];
    vis[v[0]] = vis[v[n - 1]] = 1;
    int top = 0;
    for(int i = 1; i < n - 1; i++){
      for(int j = 0; j < n; j++){
        if(i < j){
          if(i + 1 != j && b[i][j] > b[i + 1][j]){
            v[i] = b[i + 1][j];
            break;
          }else{
            p[i] = max(p[i], b[i][j]);
          }
        }else{
          if(i == j) continue;
          if(i - 1 != j && b[j][i] > b[j][i - 1]){
            v[i] = b[j][i - 1];
            break;
          }else{
            p[i] = max(p[i], b[i][j]);
          }
        }
      }
      if(v[i] == n){
        id[++top] = i;
      }
      vis[v[i]] = 1;
    }
    int tt = 0;
    for(int i = 0; i < top; i++) idx[i + 1] = i + 1;
    for(int i = 0; i < n; i++){
      if(!vis[i]){
        z[++tt] = i;
      }
    }
    int cnt = 0;
    do{
      for(int i = 0; i < n; i++){
        aa[i] = v[i];
      }
      for(int i = 0; i < top; i++){
        int j = idx[i + 1];
        aa[id[j]] = z[i + 1];
      }
      int f = 0;
      for(int i = 0; i < n; i++){
        vector<int> s(n); s[aa[i]] = 1;
        int x = 0; x += s[x];
        for(int j = i + 1; j < n; j++){
          s[aa[j]] = 1;
          while(s[x]) x++;
          f |= (x != b[i][j]);
        }
      }
      if(!f){
        break;
      }
      cnt++;
    }while(next_permutation(idx + 1, idx + 1 + top));
    for(int i = 0; i < n; i++){
      v[i] = aa[i];
    }
    return v;
  }
  if(n == 30000){
    vis[0] = 1;
    int lst = query(l, n - 1), id = l;
    for(int i = l - 1; i >= 0; i--){
      int op = query(i, n - 1);
      if(op > lst){
        v[i] = lst;
        for(int j = id - 1, opp = lst + 1; j >= 0 && opp < lst; j--, opp++) v[j] = opp, vis[opp] = 1;
        id = i;
      }
      vis[v[i]] = 1;
      lst = op;
    }
    lst = query(0, l);
    for(int i = l + 1; i < n; i++){
      int op = query(0, i);
      if(op > lst){
        v[i] = lst;
        for(int j = id + 1, opp = lst + 1; j < n && opp < lst; j++, opp++)  v[j] = opp, vis[opp]++;
        id = i;
      }
      vis[v[i]] = 1;
      lst = op;
    }
    int x = 0;
    while(vis[x]) x++;
    for(int i = 0; i < n; i++){
      if(!v[i] && l != i) vis[x] = 1, v[i] = x;
      while(vis[x]) x++;
    }
    return v;
  }
  return v;
}
