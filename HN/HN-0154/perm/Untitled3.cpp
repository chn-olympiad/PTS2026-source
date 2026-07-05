#include<bits/stdc++.h>

using namespace std;

const int N = 3e4 + 10;

struct node{
  int x, y;
};

bool operator < (const node &a, const node &b){
  return a.x > b.x;
}

set<node> s;

signed main(){
  s.insert({0, 1});
  s.insert({1, 0});
  for(node i : s){
    cout << i.x << ' ' << i.y << '\n';
  }
  return 0;
}

