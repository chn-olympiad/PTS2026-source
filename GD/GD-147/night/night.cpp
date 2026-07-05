#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define ep emplace
#define eb emplace_back
#define fr(a,b,c) for(int a = (b);a <= (c);a ++)
using namespace std;
const int N = 300;
int C,T,count_testcases;
int n,m,a[N],b[N],fl[N],fr[N],lt[N];
bool xzB;
void work3();
void workB();
int main(){
  cin.tie(0)->sync_with_stdio(0);
  freopen("night.in","r",stdin);
  freopen("night.out","w",stdout);
  cin >> C >> T;
  while(T --){
    count_testcases ++;
    cin >> n >> m;
    fr(i,1,n) cin >> a[i];
    fr(i,1,m) cin >> b[i];
    if(m == 1){work3();continue;}
    xzB = true;
    if(m < 3 || b[1] != 1 || b[2] != 1 || b[3] != 1 || a[1] != 1 || a[2] != 1 || a[3] != 1) xzB = false;
    fr(i,4,n) if(a[i] % 2 == 1) xzB = false;
    fr(i,4,m) if(b[i] % 2 == 1) xzB = false;
    if(xzB){workB();continue;} 
  }
  return 0;
}
void work3(){
  int sum = 0;
  fr(i,1,n) sum ^= a[i];
  if(sum == b[1]){
    printf("Yes\n");
    fr(i,1,n - m) printf("1 ");
    printf("\n");
  }
  else printf("No\n");
}
void workB(){
  int it = 4;
  while(it <= m && a[it] == b[it]) it ++;
  int sp = it;bool fal = false;
  fr(i,4,m) fl[i] = fr[i] = 0;
  fr(i,it,m){
    fl[i] = it;
    int sum = a[it] ^ a[it + 1] ^ a[it + 2] ^ a[it + 3];
    it += 4;
    if(it > n + 1){fal = true;break;}
    while(sum != b[i]){
      sum ^= a[it] ^ a[it + 1] ^ a[it + 2];
      it += 3;
      if(it > n + 1){fal = true;break;}
    }
    if(fal){break;}
    fr[i] = it - 1;
  }
  int sum = 0;
  fr(i,it,n) sum ^= a[i];
  if(sum) fal = true;
  fr[m] = n;
  if(fal){printf("No\n");return;}
  printf("Yes\n");
  int cnt = 0;
  for(int i = m;i >= sp;i --){
    if((fr[i] - fl[i] + 1) % 2 == 0){
      lt[i] = (fr[i] - fl[i] + 1) / 2;
      fr(j,1,lt[i]) printf("2 ");
    }
    else{
      printf("2 2 1 ");
      lt[i] = (fr[i] - fl[i] - 2) / 2;
      fr(j,1,lt[i]) printf("2 ");
    }
  }
  fr(i,sp,m){
    fr(j,1,lt[i] / 3) printf("1 1 2 ");
    printf("1 ");
  }
  printf("\n");
}
