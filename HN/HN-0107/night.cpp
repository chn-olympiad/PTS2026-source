#include<bits/stdc++.h>
using namespace std;
int C, T;

const int N=260;
int n, m, a[N], b[N];

void Um_nik() {
  cin>> n>> m;
  for(int i=0; i<n; i++) cin>> a[i];
  for(int i=0; i<m; i++) cin>> b[i];
  if(n==m) {
    bool fl=1;
    for(int i=0; i<n; i++) if(a[i]!=b[i]) { fl=0; break; }
    cout<< (fl? "Yes\n": "No\n");
    return ;
  }
  for(int S=0; S<(1<<n-m); S++) {
    deque<int> q;
    for(int i=0; i<n; i++) q.emplace_back(a[i]);
    for(int i=n-m; ~i; i--) {
      if((S>>i&1)) {
        int u=q.back(); q.pop_back();
        int v=q.back(); q.pop_back();
        q.emplace_front(u^v);
      } else {
        int u=q.front(); q.pop_front();
        int v=q.front(); q.pop_front();
        q.emplace_back(u^v);
      }
    }
    bool fl=1;
    for(int i=0; i<m; i++) if(q[i]!=b[i]) { fl=0; break; }
    if(fl) {
      cout<< "Yes\n";
      for(int i=n-m; ~i; i--) cout<< (S>>i&1)+1<< ' ';
      cout<< '\n';
      return ;
    }
  }
  cout<< "No\n";
}

int main() {
  cin.tie(nullptr)->sync_with_stdio(0);
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  cin>> C>> T; while(T--) Um_nik();
  return 0;
}