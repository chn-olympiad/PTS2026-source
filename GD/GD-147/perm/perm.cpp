#include<bits/stdc++.h>
#include "perm.h"
#define ll long long
#define ull unsigned long long
#define fr(a,b,c) for(int a = (b);a <= (c);a ++)
#define ep emplace
#define eb emplace_back
using namespace std;
const int N = 40000;
int C,n;
vector<int> ans;
bool exs[N];
void init(int c,int t){C = c;}
void workA();void workB();void workall();
vector<int> perm(int N){
  n = N;
  if(C == 9 || C == 10) workA();
  else if(C == 11 || C == 12) workB();
  else workall();
  return ans;
}
void workA(){
  vector<int> qryback(n + 10,0);
  ans.clear(),ans.resize(n,0),memset(exs,0,sizeof(exs)),qryback[0] = 1;
  fr(i,1,n - 1) exs[qryback[i] = query(0,i)] = true;
  int it = 2;
  while(exs[it]) it ++;
  fr(i,1,n - 1){
    if(qryback[i] > qryback[i - 1]) ans[i] = qryback[i - 1];
    else{
      ans[i] = it ++;
      while(exs[it]) it ++;
    }
  }
}
void workB(){
  ans.clear(),ans.resize(n,0),memset(exs,0,sizeof(exs));
  int l = 0,r = n - 1;
  while(l < r){
    int mid = l + r >> 1;
    if(query(0,mid) == 0) l = mid + 1;
    else r = mid;
  }
  if(l < n / 2){
    fr(i,1,l){
      exs[ans[i - 1] = query(i,n - 1)] = true;
    }
    int it = 1;
    while(exs[it]) it ++;
    fr(i,l + 1,n - 1){
      ans[i] = it ++;
      while(exs[it]) it ++;
    }
  }
  else{
    fr(i,l + 1,n - 1){
      exs[ans[i] = query(0,i - 1)] = true;
    }
    int it = 1;
    while(exs[it]) it ++;
    for(int i = l - 1;i >= 0;i --){
      ans[i] = it ++;
      while(exs[it]) it ++;
    }
  }
}
map<pair<int,int>,int> mp;
mt19937 rnd(time(0));
int qry(int l,int r){
  if(mp.find({l,r}) != mp.end()) return mp[{l,r}];
  return mp[{l,r}] = query(l,r);
}
int sgl[N << 3],sgr[N << 3],tgl[N << 3],tgr[N << 3];
void build(int k,int l,int r){
  sgl[k] = tgl[k] = 0,sgr[k] = tgr[k] = n - 1;
  if(l == r) return;
  int mid = l + r >> 1;
  build(k << 1,l,mid),build(k << 1 | 1,mid + 1,r);
}
void pushdownl(int k){
  if(!tgl[k]) return;
  tgl[k << 1] = max(tgl[k << 1],tgl[k]),tgl[k << 1 | 1] = max(tgl[k << 1 | 1],tgl[k]);
  sgl[k << 1] = max(sgl[k << 1],tgl[k]),sgl[k << 1 | 1] = max(sgl[k << 1 | 1],tgl[k]);
  tgl[k] = 0;
}
void pushdownr(int k){
  if(tgr[k] == n - 1) return;
  tgr[k << 1] = min(tgr[k << 1],tgr[k]),tgr[k << 1 | 1] = min(tgr[k << 1 | 1],tgr[k]);
  sgr[k << 1] = min(sgr[k << 1],tgr[k]),sgr[k << 1 | 1] = min(sgr[k << 1 | 1],tgr[k]);
  tgr[k] = n - 1;
}
void apl(int k,int l,int r,int x,int y,int num){
  if(y < l || x > r) return;
  if(x <= l && y >= r){tgl[k] = max(tgl[k],num),sgl[k] = max(sgl[k],num);return;}
  int mid = l + r >> 1;
  pushdownl(k);
  apl(k << 1,l,mid,x,y,num),apl(k << 1 | 1,mid + 1,r,x,y,num);
}
void apr(int k,int l,int r,int x,int y,int num){
  if(y < l || x > r) return;
  if(x <= l && y >= r){tgr[k] = min(tgr[k],num),sgr[k] = min(sgr[k],num);return;}
  int mid = l + r >> 1;
  pushdownr(k);
  apr(k << 1,l,mid,x,y,num),apr(k << 1 | 1,mid + 1,r,x,y,num);
}
int qryl(int k,int l,int r,int aim){
  if(l == r) return sgl[k];
  int mid = l + r >> 1;
  pushdownl(k);
  if(aim <= mid) return qryl(k << 1,l,mid,aim);
  return qryl(k << 1 | 1,mid + 1,r,aim);
}
int qryr(int k,int l,int r,int aim){
  if(l == r) return sgr[k];
  int mid = l + r >> 1;
  pushdownr(k);
  if(aim <= mid) return qryr(k << 1,l,mid,aim);
  return qryr(k << 1 | 1,mid + 1,r,aim);
}
void workall(){
  ans.clear(),ans.resize(n,0),mp.clear(),build(1,1,n);
  int nq = 1,ql,qr,mid,rp,l = 0,r = n - 1;
  while(l < r){
    mid = l + r >> 1;
    if(qry(0,mid) == 0) l = mid + 1;
    else r = mid;
  }
  ql = qr = l;
  set<int> st;
  fr(i,1,n - 1){
    if(nq > i){
      ans[*st.begin()] = i,st.erase(st.begin());
      continue;
    }
    if(rnd() % 2 == 0){
      l = qryl(1,1,n,i) - 1,r = ql - 1;
      while(l < r){
        mid = l + r + 1 >> 1,rp = qry(mid,qr);
        apl(1,1,n,1,rp - 1,mid);
        if(rp > i) l = mid;
        else r = mid - 1;
      }
      if(l == -1){
        l = qr + 1,r = qryr(1,1,n,i);
        while(l < r){
          mid = l + r >> 1,rp = qry(ql,mid);
          apr(1,1,n,1,rp - 1,mid);
          if(rp > i) r = mid;
          else l = mid + 1;
        }
      }
    }
    else{
      l = qr + 1,r = qryr(1,1,n,i) + 1;
      while(l < r){
        mid = l + r >> 1,rp = qry(ql,mid);
        apr(1,1,n,1,rp - 1,mid);
        if(rp > i) r = mid;
        else l = mid + 1;
      }
      if(l == n){
        l = qryl(1,1,n,i),r = ql - 1;
        while(l < r){
          mid = l + r + 1 >> 1,rp = qry(mid,qr);
          apl(1,1,n,1,rp - 1,mid);
          if(rp > i) l = mid;
          else r = mid - 1;
        }
      }
    }
    ans[l] = i;
    if(l < ql){
      fr(i,l + 1,ql - 1) st.ep(i);
      nq = qry(ql = l,qr);
    }
    if(l > qr){
      fr(i,qr + 1,l - 1) st.ep(i);
      nq = qry(ql,qr = l);
    }
  }
}

/*
better grader:


#include <bits/stdc++.h>
#include "perm.h"

namespace grader {
    int n, m;
    std::vector<int> p;
    int ask(std::vector<int> w) {
        std::vector<int> s(n);
        for (int x: w) s[x] = 1;
        for (int i = 0; i < n; i++)
            if (!s[i])
                return i;
        return n;
    }
    int query(int l, int r) {
        if (l < 0 or r > n - 1 or l > r) {
            std::cout << "Invalid operation." << std::endl;
            exit(0);
        }
        m++;
        return ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
    }
}
int query (int l, int r) {
    return grader::query(l, r);
}

signed main() {
    // freopen("perm.in","r",stdin);
    int c, t, m = 0;
    std::cin >> c >> t;
    init(c, t);
    for (int i = 1; i <= t; i++) {
        if(t <= 10 || t <= 100 && i % 5 == 0 ||i % 100 == 0) printf("Case# %d:\n",i);
        int n;
        std::cin >> n;
        std::vector<int> p(n);
        for (int j = 0; j < n; j++) std::cin >> p[j];
        grader::n = n;
        grader::m = 0;
        grader::p = p;
        auto q = perm(n);
        if(t <= 10 || t <= 100 && i % 5 == 0 ||i % 100 == 0) printf("Receive answer.\n");
        if (static_cast<int>(q.size()) != n) {
            std::cout << "Invalid answer size." << std::endl;
            return 0;
        }
        std::vector<int> f(n);
        for (int j = 0; j < n; j++) {
            if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
                std::cout << "Invalid answer. " << std::endl;
                return 0;
            }
            f[q[j]] = 1;
        }
        for (int l = 0; l < n; l++){
            std::set<int> stp,stq;
            for(int i = 0;i <= n;i ++) stp.emplace(i),stq.emplace(i);
            stp.erase(p[l]),stq.erase(q[l]);
            for (int r = l; r < n; r++) {
                stp.erase(p[l]),stq.erase(q[l]);
                if ((*stp.begin()) != (*stq.begin())) {
                    std::cout << "Wrong answer. " << l << " " << r << std::endl;
                    return 0;
                }
            }
        }
        m = std::max(m, grader::m);
    }
    std::cout << "Correct.\n" << m << std::endl;
    return 0;
}



*/
/*
Data Maker:



#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define fr(a,b,c) for(int a = (b);a <= (c);a ++)
#define ep emplace
#define eb emplace_back
using namespace std;
int C,T,n;
mt19937 rnd(time(0));
int main(){
  cin.tie(0)->sync_with_stdio(0);
  printf("Input C: ");
  cin >> C;
  printf("Input T: ");
  cin >> T;
  printf("Input n: ");
  cin >> n;
  freopen("perm.in","w",stdout);
  printf("%d %d\n",C,T);
  while(T --){
    vector<int> p(n);
    iota(p.begin(),p.end(),0);
    shuffle(p.begin(),p.end(),rnd);
    if(C >= 9 && C <= 10){
      int x = 0;
      fr(i,1,n - 1) if(p[i] == 0) x = i;
      swap(p[0],p[x]);
    }
    if(C >= 11 && C <= 12){
      auto x = p.begin();
      for(;x != p.end();x ++){
        if(*x == 0) break;
      }
      sort(p.begin(),x);
      reverse(p.begin(),x);
      sort(x,p.end());
    }
    printf("%d\n",n);
    fr(i,0,n - 1) printf("%d ",p[i]);
    printf("\n");
  }
  return 0;
}



*/