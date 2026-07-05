#include "starmap.h"
#include<bits/stdc++.h>

using namespace std;

void init(int c, int t) {
    return;
}

const int M=500*500/2;
using bt=bitset<M>;

int sz;
struct basis{
  vector<bt> c;
  basis(){
    c=vector<bt>(sz);
  }

  void ins(bt x){
    for(int i=sz-1; i>=0; i--){
      if(x[i]){
        if(c[i][i]){
          x=x^c[i];
        }
        else{
          c[i]=x;
          return ;
        }
      }
    }
  }

  void build(){
    for(int i=0; i<sz; i++){
      if(!c[i][i]) continue;
      for(int j=i+1; j<sz; j++){
        if(c[j][i]){
          c[j]=c[j]^c[i];
        }
      }
    }
  }

  int get(bt &now){
    for(int i=sz-1; i>=0; i--){
      if(now[i]==0){
        if(c[i][i]){
          now=now^c[i];
        }
      }
    }
    return now.count();
  }

};

mt19937 gen(chrono::steady_clock::now().time_since_epoch().count());

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
  auto get_ans=[&]{
    if(k%2==0){
      int ret=n*(n-1)/2;
      //cerr<<"n k : "<<n<<' '<<k<<" - "<<ret%2<<' '<<k%4<<endl;
      int fg=0;
      for(int i=0; i<m; i++){
        if(u[i]==1&&v[i]==2) fg=1;
      }
      if(!fg){
        if(k%4==0&&(ret-1-m)%2==0){
          ret--;
        }
      }
      else{
        if(k%4==0&&(ret-1-(m-1))%2==1){
          ret--;
        }
      }
      report(ret);
      return ;
    }
    vector<vector<int>> id(n,vector<int>(n));
    int idx=0;
    for(int i=0; i<n; i++){
      for(int j=i+1; j<n; j++){
        id[i][j]=idx;
        idx++;
      }
    }
    sz=idx;
    if(k%4==3){
      int top=n-1;

      /*
      cerr<<sz<<' '<<k<<endl;
      for(int i=sz-1; i>=0; i--){
        if(bs.c[i][i]) top=i;
        for(int j=sz-1; j>=0; j--){
          cerr<<bs.c[i][j];
        }
        cerr<<endl;
      }
      cerr<<endl;
      */

      bt now;
      for(int i=0; i<m; i++){
        int x=u[i]-1;
        int y=v[i]-1;
        if(x>y) swap(x,y);
        now[id[x][y]]=1;
      }

      int cnt=sz;
      for(int i=n-2; i>=0; i--){
        for(int j=n-2; j>i; j--){
          cnt--;
          if(!now[cnt]){
            now[cnt]=1;
            now[i]=now[i]^1;
            now[j]=now[j]^1;
          }
        }
      }
      //cerr<<"cnt&top 3 : "<<cnt<<' '<<top<<endl;

      int w=now.count();
      //for(int i=sz-1; i>=0; i--) cerr<<now[i];
      //cerr<<endl;
      int cc=0;
      for(int i=0; i<top; i++){
        if(!now[i]) cc++;
      }
      w+=cc/2;
      report(w);
    }
    else{
      int top=n;
      bt now;
      for(int i=0; i<m; i++){
        int x=u[i]-1;
        int y=v[i]-1;
        if(x>y) swap(x,y);
        now[id[x][y]]=1;
      }
      int cnt=sz;
      for(int i=n-2; i>1; i--){
        for(int j=n-2; j>i; j--){
          cnt--;
          if(!now[cnt]){
            now[cnt]=1;
            now[i]=now[i]^1;
            now[j]=now[j]^1;
            now[top-1]=now[top-1]^1;
            now[0]=now[0]^1;
            now[1]=now[1]^1;
          }
        }
      }
      for(int i=n-2; i>1; i--){
        cnt--;
        if(!now[cnt]){
          now[cnt]=1;
          now[i]=now[i]^1;
          now[top-1]=now[top-1]^1;
          now[0]=now[0]^1;
        }
      }
      for(int i=n-2; i>1; i--){
        cnt--;
        if(!now[cnt]){
          now[cnt]=1;
          now[i]=now[i]^1;
          now[top-1]=now[top-1]^1;
          now[1]=now[1]^1;
        }
      }
      //cerr<<"cnt&top 1 : "<<cnt<<' '<<top<<endl;

      int cc=0;
      for(int i=2; i<top-1; i++){
        if(!now[i]) cc++;
      }
      int w=now.count(),mx=0;
      int t=(cc/4)*2;
      //cerr<<"cc=="<<cc<<' '<<w<<endl;
      w+=t;
      //cerr<<w<<endl;
      mx=max(mx,w);
      int tmp=0;
      if(cc-t*2>0){
        tmp=1;
        if(now[top]==0) tmp++;
        else tmp--;
        if(now[0]&&now[1]) tmp--;
        else tmp++;
      }
      //cerr<<t<<' '<<tmp<<" | "<<now[top]<<' '<<now[0]<<' '<<now[1]<<' '<<cc<<endl;
      mx=max(mx,w+tmp-1);
      if(cc-2*t>0) if(now[top]==1&&((now[0]^now[1])==1)) mx=max(mx,w+2);
      if(cc-2*t>2) if(now[top]==1&&(now[0]|now[1])==0) mx=max(mx,w+4);
      if(cc-2*t>=2){
        tmp=0;
        if(now[0]==0&&now[1]==0){
          tmp+=2;
        }
        mx=max(mx,w+tmp);
        t++;
        int dlt=1-(now[top]==1)-(now[0]==1)-(now[1]==1)+(now[top]==0)+(now[0]==0)+(now[1]==0);
        now[top]=now[top]^1;
        now[0]=now[0]^1;
        now[1]=now[1]^1;
        w+=dlt;
        if(cc-t*2>0){
          tmp=1;
          if(now[top]==0) tmp++;
          else tmp--;
          if(now[0]&&now[1]) tmp--;
          else tmp++;
        }
        if(tmp>1){
          w+=(tmp-1);
        }
        mx=max(mx,w);
      }
      report(mx);
    }
  };

  get_ans();

  if(k==3){
    vector<vector<int>> g(n+1,vector<int>(n+1));
    for(int i=0; i<m; i++){
      g[u[i]][v[i]]=1;
      g[v[i]][u[i]]=1;
    }
    vector<vector<int>> op;
    auto now=g;
    for(int i=2; i<=n; i++){
      for(int j=i+1; j<=n; j++){
        if(!g[i][j]){
          op.push_back({1,i,j});
          now[i][j]^=1;
          now[i][1]^=1;
          now[j][1]^=1;
          now[j][i]^=1;
          now[1][i]^=1;
          now[1][j]^=1;
        }
      }
    }
    vector<int> P;
    for(int i=2; i<=n; i++){
      if(!now[i][1]) P.emplace_back(i);
    }
    for(int i=1; i<P.size(); i+=2){
      int x=P[i],y=P[i-1];
      now[x][y]^=1;
      now[x][1]^=1;
      now[y][1]^=1;
      now[y][x]^=1;
      now[1][x]^=1;
      now[1][y]^=1;
      op.push_back({1,x,y});
    }
    sort(op.begin(),op.end());
    op.erase(unique(op.begin(),op.end()),op.end());
    for(auto t:op){
      invert(t);
    }
  }
}

/*

g++ grader.cpp k3.cpp -o i -std=gnu++14 -O2 -static

*/
