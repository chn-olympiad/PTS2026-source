#include<bits/stdc++.h>
#define ll long long
#define pb emplace_back
using namespace std;

const int N = 3000 + 5, M = 3000 + 5;
const ll mod = 998244353;

inline void chkmax(int& x, int y){if(x < y) x = y;}
inline void chkmin(int& x, int y){if(x > y) x = y;}
inline void chkmax(ll& x, ll y){if(x < y) x = y;}
inline void chkmin(ll& x, ll y){if(x > y) x = y;}
inline void ADD(ll& x, ll y){x += y; (x >= mod) ? (x -= mod) : 0ll;}
inline void MUL(ll& x, ll y){x = x * y % mod;}

inline ll qpow(ll x, int y){
  ll ret = 1;
  for(; y; y >>= 1, x = x * x % mod) if(y & 1) ret = ret * x % mod;
  return ret;
}

int Wh;
int n, m, k, bfans[N];
string str;

bool dfs(int step){
  if(step == n + 1){
    bool ex = 0; int cnt = 0;
    for(int i = 1; i <= n; i++){
      for(int j = i; j <= n; j++){
        if(bfans[j] > str[j - i + 1] - '0') break;
        if(bfans[j] < str[j - i + 1] - '0'){cnt += (n - j + 1); break;}
        if(j - i + 1 == m){ex = 1; break;}
        cnt++;
      }
    } 
    if(ex && cnt == k) return 1;
    return 0;
  }
  for(int i = 0; i < 2; i++){
    bfans[step] = i;
    if(dfs(step + 1)) return 1;
  } return 0;
}

bool check(){return dfs(1);}

void bf(){
  n = m;
  while(!check() && n <= 15) n++;
  if(n == 16) cout << "Impossible\n";
  else{
    for(int i = 1; i <= n; i++) cout << bfans[i];
    cout << "\n";
  }
}

int f[N], lstf[N]; 

int getval(int len){
  if(len < m) return len * (len + 1) / 2;
  return (m - 1) * (len - (m - 1)) + m * (m - 1) / 2;
}

void sub1(){
  for(int i = 1; i <= k; i++){
    f[i] = 1e9;
    for(int j = 1; j <= i; j++){
      if(i < getval(j)) break;
      int vj = f[i - getval(j)] + j + 1;
      if(vj < f[i]) f[i] = vj, lstf[i] = j;
      else if(vj == f[i]) chkmax(lstf[i], j);
    }   
  }
  if(m > lstf[k]) cout << "Impossible\n";
  else{
    while(k){
      int j = lstf[k];
      k -= getval(j); 
      for(int i = 1; i <= j; i++) cout << 0;
      if(k) cout << 1;
    } cout << "\n";
  }
}

int getval2(int len){
  if(len <= m) return len * (len + 1) / 2;
  return m * (len - m) + m * (m + 1) / 2;
}

void sub2(){
  int n = m;
  for(int i = 1; i <= k; i++){
    f[i] = 1e9;
    for(int j = 1; j <= i; j++){
      if(i < getval2(j)) break;
      int vj = f[i - getval2(j)] + j + 1;
      if(vj < f[i]) f[i] = vj, lstf[i] = j;
      else if(vj == f[i]) chkmax(lstf[i], j);
    }   
  } int K = k;
  while(n < N){
    k = n * (n + 1) / 2 - K;
    if(k >= 0 && m <= lstf[k]){
      while(k){
        int j = lstf[k];
        k -= getval2(j); 
        for(int i = 1; i <= j; i++) cout << 1;
        if(k) cout << 0;
      } cout << "\n"; 
      break;
    } n++;
  }
  if(n == N) cout << "Impossible\n"; 
}

void solve(){
  cin >> m >> k >> str; str = "*" + str;
  if(Wh <= 3) bf();
  else if(Wh <= 6) sub1();
  else if(Wh <= 9) sub2();
}
void clr(){
  
}

signed main(){
  //freopen("string.in", "r", stdin);
  //freopen("string.out", "w", stdout); 
  ios::sync_with_stdio(0);
  cin.tie(0); cout.tie(0);
  int T = 1; cin >> Wh >> T; while(T--) solve(), clr();

  return 0;
}
