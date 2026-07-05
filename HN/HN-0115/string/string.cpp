#include<bits/stdc++.h>

using namespace std;

const int N = 55;
const int M = 3005;

struct Node_sub2{
  int i, sum, cnt;
  bool flag;
}que_sub2[2 * N * M];

struct node_sub2{
  int i, sum, op;
  bool flag;
}pre_sub2[N][M][2];

struct node_sub3{
  int i, j, sum;
  bool flag;
}pre[2 * N][2 * N][M][2];

bool vis_sub2[N][M][2];
int dp[2 * N][2 * N][M][2];
int c, T, n, k, head, tail, ttt[N];
string s;

void solve(){
  cin >> n >> k >> s;
  int now = 0;
  for(int i = 0; i < n; i++){
    now = now * 2 + s[i] - '0';
  }
  for(int len = n; len <= 15; len++){
    for(int i = 0; i < (1 << len); i++){
      for(int j = 0; j < len; j++){
        ttt[j] = ((i >> j) & 1);
      }
      bool flag = 0;
      for(int j = 0; j < len; j++){
        int sum = 0;
        for(int k = j; k < len; k++){
          sum = sum * 2 + ttt[k];
          if(sum == now && k - j + 1 == n){
            flag = 1;
            break;
          }
        }
        if(flag) break;
      }
      if(!flag) continue;
      int nw = 0;
      for(int j = 0; j < len; j++){
        int sum = 0;
        for(int k = j; k < len; k++){
          if(k - j + 1 <= n){
            sum += (1 << (n - (k - j + 1))) * ttt[k];
          }
          if(sum < now || sum == now && k - j + 1 < n){
            nw++;
          }
        }
      }
      if(nw == k){
        for(int j = 0; j < len; j++) cout << ttt[j];
        cout << '\n';
        return ;
      }
    }
  }
  cout << "Impossible\n";
}

void Record_sub2(int i, int sum, int cnt, bool flag, node_sub2 nw){
  if(i > n || sum > k || vis_sub2[i][sum][flag]) return ;
  vis_sub2[i][sum][flag] = 1;
  pre_sub2[i][sum][flag] = nw;
  que_sub2[++tail] = {i, sum, cnt, flag};
}

void print_sub2(int i, int sum, bool flag){
  if(i == 0 && sum == 0) return ;
  print_sub2(pre_sub2[i][sum][flag].i, pre_sub2[i][sum][flag].sum, pre_sub2[i][sum][flag].flag);
  cout << pre_sub2[i][sum][flag].op;
}

void solve2(){
  cin >> n >> k >> s;
  s = ' ' + s;
  head = 1, tail = 0;
  for(int i = 0; i <= n; i++){
    for(int j = 0; j <= k; j++){
      pre_sub2[i][j][0] = {-1, -1, -1, 0};
      vis_sub2[i][j][0] = 0;
      pre_sub2[i][j][1] = {-1, -1, -1, 0};
      vis_sub2[i][j][1] = 0;
    }
  }
  Record_sub2(0, 0, 0, 0, {-1, -1});
  while(head <= tail){
    Node_sub2 q = que_sub2[head++];
    if(q.sum == k && q.flag == 1){
      print_sub2(q.i, q.sum, q.flag);
      cout << '\n';
      return ;
    }
    Record_sub2(min(n, q.i + 1), q.sum + min(n - 1, q.i + 1), q.cnt + 1, (q.flag || q.i + 1 >= n), {q.i, q.sum, 0, q.flag});
    Record_sub2(0, q.sum, q.cnt + 1, q.flag, {q.i, q.sum, 1, q.flag});
  }
  cout << "Impossible\n";
}

string nnw;

void print(int i, int j, int sum, bool flag){
  if(j < 0) return ;
  print(pre[i][j][sum][flag].i, pre[i][j][sum][flag].j, pre[i][j][sum][flag].sum, pre[i][j][sum][flag].flag);
  //cout << i << ' ' << j << ' ' << sum << ' ' << flag << '\n';
  if(i > 0){
    cout << (j != 0);
    nnw += char((j != 0) + 48);
  }
}

void solve3(){
  string tt;
  nnw = tt;
  cin >> n >> k >> s;
  for(int i = 0; i <= 100; i++){
    for(int j = 0; j <= 100; j++){
      for(int x = 0; x <= k; x++){
        dp[i][j][x][0] = 101;
        pre[i][j][x][0] = {-1, -1, -1, 0};
        dp[i][j][x][1] = 101;
        pre[i][j][x][1] = {-1, -1, -1, 0};
      }
    }
  }
  for(int i = n; i <= 100; i++){
    for(int j = 0; j <= i; j++){
      dp[i][j][0][(j >= n)] = i;
    }
  }
  for(int i = 100; i >= 1; i--){
    for(int j = 0; j <= i; j++){
      for(int x = 0; x <= k; x++){
        if(j == 0){
          for(int p = 0; p <= i; p++){
            if(x + i <= k){
              if(dp[i][j][x][0] < dp[i - 1][p][x + i][(p >= n)]){
                dp[i - 1][p][x + i][(p >= n)] = dp[i][j][x][0];
                pre[i - 1][p][x + i][(p >= n)] = {i, j, x, 0};
              }
              if(dp[i][j][x][1] < dp[i - 1][p][x + i][1]){
                dp[i - 1][p][x + i][1] = dp[i][j][x][1];
                pre[i - 1][p][x + i][1] = {i, j, x, 1};
              }
            }
          }
        }
        else{
          int nw = x + (j >= n ? n - 1 : i);
          if(nw <= k && dp[i][j][x][0] < dp[i - 1][j - 1][nw][(nw >= n)]){
            dp[i - 1][j - 1][nw][(nw >= n)] = dp[i][j][x][0];
            pre[i - 1][j - 1][nw][(nw >= n)] = {i, j, x, 0};
          }
          if(nw <= k && dp[i][j][x][1] < dp[i - 1][j - 1][nw][1]){
            dp[i - 1][j - 1][nw][1] = dp[i][j][x][1];
            pre[i - 1][j - 1][nw][1] = {i, j, x, 1};
          }
        }
      }
    }
  }
  if(dp[0][0][k][1] <= 100){
    print(0, 0, k, 1);
    cout << '\n';
    /*int su = 0;
    for(int i = 0; i < nnw.size(); i++){
      string tttt;
      for(int j = i; j < nnw.size(); j++){
        tttt += nnw[j];
        if(tttt < s){
          su++;
        }
      }
    }
    cout << su << '\n';*/
    return ;
  }
  cout << "Impossible\n";
}

int main(){
  //freopen("string3.in", "r", stdin);
  //freopen("answer.out", "w", stdout);
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  for(cin >> c >> T; T--; ){
    if(c <= 3){
      solve();
    }
    else if(c <= 6){
      solve2();
    }
    else if(c <= 9){
      solve3();
    }
  }
  return 0;
}
