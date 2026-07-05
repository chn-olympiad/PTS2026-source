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

int g[N][N][2], lstg[N][N][2];

void sub2(){
  n = m;
  while(n < max(500, 2000 / m)){
    g[0][0][0] = 1;
    for(int i = 1; i <= n; i++){
      for(int j = 0; j <= k; j++){
        g[i][j][0] = g[i][j][1] = 0;
        for(int L = i; L; L--){
          int val = n - i + 1 + ((i - L < m) ? (2 * n - i - L + 1) * (i - L) / 2 : (2 * n - m - 2 * i) * (m - 1) / 2 + (m - 1) * (i - L - m + 1));
          if(val > j) break;
          bool fl = (i - L >= m);
          if(g[L - 1][j - val][0]){
            g[i][j][0] = 1, lstg[i][j][0] = L;
            if(fl) g[i][j][1] = 1, lstg[i][j][1] = L;
          }
          if(g[L - 1][j - val][1]) g[i][j][1] = 1, lstg[i][j][1] = L;
        }
      }
    }
    for(int i = 0; i <= n; i++){
      int Rval = ((n - i < m) ? (1 + n - i) * (n - i) / 2 : (m - 1) * (n - i - m + 1) + (m - 1) * m / 2);
      if(Rval <= k && (g[i][k - Rval][1] || (g[i][k - Rval][0] && n - i >= m))){
        vector<int> vec; k -= Rval; vec.pb(n + 1);
        int op = 1;
        while(i >= 0){
          vec.pb(i); int L = lstg[i][k][op];
          k -= n - i + 1 + ((i - L < m) ? (2 * n - i - L + 1) * (i - L) / 2 : (2 * n - m - 2 * i) * (m - 1) / 2 + (m - 1) * (i - L - m + 1)); 
          i = L - 1; if(i >= 0 && !g[i][k][op]) op ^= 1;
        } vec.pb(0);
        for(int i = vec.size() - 1; i > 0; i--){
          if(vec[i]) cout << 0;
          for(int j = vec[i] + 1; j < vec[i - 1]; j++) cout << 1;
        } cout << "\n"; return;
      }
    }
    n++; //cerr << n << "\n";
  } cout << "Impossible\n";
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
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout); 
  ios::sync_with_stdio(0);
  cin.tie(0); cout.tie(0);
  int T = 1; cin >> Wh >> T; while(T--) solve(), clr();

  return 0;
}
