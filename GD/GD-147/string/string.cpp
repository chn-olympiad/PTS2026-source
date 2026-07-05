#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define ep emplace
#define eb emplace_back
#define fr(a,b,c) for(int a = (b);a <= (c);a ++)
using namespace std;
int C,T;
int n,k;
string s,ans,s_nospace;
void work1();void workB();
int main(){
  cin.tie(0)->sync_with_stdio(0);
  freopen("string.in","r",stdin);
  freopen("string.out","w",stdout);
  cin >> C >> T;
  while(T --){
    ans = "";
    cin >> n >> k >> s;
    s_nospace = s,s = " " + s;
    if(C <= 3){work1();}
    else if(C <= 6){workB();}
    if(ans != ""){for(auto c : ans) if(c != ' ') printf("%c",c);printf("\n");}
    else printf("Impossible\n");
  }
  return 0;
}
string tostring(int x){
  string rt = "";
  while(x) rt += (x & 1) + '0',x >>= 1;
  return rt;
}
bool check(string x){
  int m = x.size() - 1,cnt = 0;
  fr(l,1,m){
    bool ls = false;
    fr(r,l,m){
      if(ls){cnt ++;continue;}
      if(r - l + 1 > n) break;
      if(x[r] < s[r - l + 1]){ls = true,cnt ++;continue;}
      else if(x[r] > s[r - l + 1]) break;
      if(r - l + 1 == n) break;
      cnt ++;
    }
  }
  return cnt == k;
}
void work1(){
  fr(i,n,15){
    if((1 << i - n) * (i - n + 1) < (1 << i)){
      fr(j,0,i - n){
        fr(k,0,(1 << j) - 1){
          fr(l,0,(1 << i - n - j) - 1){
            string x = " " + tostring(k);
            while(x.size() <= j) x += "0";
            x += s_nospace + tostring(l);
            while(x.size() <= i) x += "0";
            if(check(x)){ans = x;return;}
          }
        }
      }
    }
    else{
      fr(j,0,(1 << i) - 1){
        string x = " " + tostring(j);
        while(x.size() <= i) x += "0";
        bool find = false;
        fr(j,1,i - n + 1){
          bool fal = false;
          fr(k,1,n) if(x[j + k - 1] != s[k]){fal = true;break;}
          if(!fal){find = true;break;}
        }
        if(find && check(x)){ans = x;return;}
      }
    }
  }
}
void startB(int x){
  string stmp = "";
  fr(i,1,x) stmp += "0";
  int tmpk = k - (2 * x - n + 2) * (n - 1) / 2;
  while(tmpk){
    stmp += "1";
    fr(m,1,n + 1000){
      int tmp,tmpnxt;
      if(m < n) tmp = m * (m + 1) / 2;
      else tmp = (2 * m - n + 2) * (n - 1) / 2;
      if(m < n - 1) tmpnxt = (m + 1) * (m + 2) / 2;
      else tmpnxt = (2 * m - n + 4) * (n - 1) / 2;
      if(tmpnxt > tmpk){
        tmpk -= tmp;
        fr(i,1,m) stmp += "0";
        break;
      }
    }
  }
  if(ans == "" || stmp.size() < ans.size()) ans = stmp;
}
void workB(){
  fr(m,n,n + 1000){
    int tmp = (2 * m - n + 2) * (n - 1) / 2;
    if(tmp > k) break;
    startB(m);
  }
}