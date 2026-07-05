// Tiao bu chu lai, wo yi ji ku
#include<bits/stdc++.h>
#define rep(i, a, b) for (int i=(a),i##__END__=(b);i<=i##__END__;++i)
#define drep(i, a, b) for (int i=(a),i##__END__=(b);i>=i##__END__;--i)
using namespace std;
using ll = long long;

#include "starmap.h"

int caseid;

void init(int c, int t) {
  caseid=c;
  return;
}
int deg[505];
bitset<505>E[505];
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
  rep(i,0,n+1)deg[i]=0;
  rep(i,0,m-1)++deg[u[i]],++deg[v[i]];
  // cout<<n<<' '<<m<<' '<<k<<'\n';
  int ans=0;
  if (k%2==0){
    ans=n*(n-1)/2;
    rep(i,1,n)deg[i]=n-1;
    if ((k*(k-1)/2)%2==0&&m%2!=ans%2)--deg[1],--deg[2],--ans;
  }else{
    rep(i,1,n){
      if (deg[i]%2==(n-1)%2)deg[i]=n-1;
      else deg[i]=n-2;
    }
    ans=accumulate(deg+1,deg+n+1,0)/2;
    if ((k*(k-1)/2)%2==0&&m%2!=ans%2){
      ----deg[n];
      ans=accumulate(deg+1,deg+n+1,0)/2;
      if (ans==n*(n-1)/2-1){
        // You cannot delete a self-loop
        // Thank you, strong samples
        ----deg[n-1],----deg[n-2];
        ans=accumulate(deg+1,deg+n+1,0)/2;
      }
      // cout<<"A "<<(n*(n-1)/2-ans)<<'\n';
    }
  }
  report(ans);
  if (k==3){
    rep(i,0,n+1)E[i].reset();
    rep(i,0,m-1)E[u[i]][v[i]]=E[v[i]][u[i]]=1;
    vector<vector<int>>out;
    while ((int)out.size()<p){
      int u=0;
      rep(i,1,n)if ((int)E[i].count()!=deg[i]){
        u=i;
        break;
      }
      if (!u)break;
      vector<int>vec;
      rep(i,1,n)if (u!=i&&!E[u][i])vec.push_back(i);
      assert((int)vec.size()>1);
      int x=vec[0],y=vec[1];
      E[u].flip(x),E[u].flip(y);
      E[x].flip(u),E[x].flip(y);
      E[y].flip(u),E[y].flip(x);
      out.push_back({u,x,y});
    }
    for (auto vec:out)invert(vec);
    return ;
  }
  if (caseid<=10){
    rep(i,0,n+1)E[i].reset();
    rep(i,0,m-1)E[u[i]][v[i]]=E[v[i]][u[i]]=1;
    vector<vector<int>>out;
    while ((int)out.size()<p){
      int u=0;
      rep(i,1,n)if ((int)E[i].count()!=deg[i]){
        u=i;
        break;
      }
      if (!u)break;
      vector<int>vec;
      rep(i,1,n)if (u!=i&&!E[u][i])vec.push_back(i);
      if ((int)vec.size()<k-1){
        rep(i,1,n)if (u!=i&&E[u][i])vec.push_back(i);
      }else sort(vec.begin(),vec.end(),[&](int x,int y){
        return E[x].count()<E[y].count();
      });
      while ((int)vec.size()>k-1)vec.pop_back();
      vec.push_back(u);
      for (auto v1:vec)for (auto v2:vec)
        if (v1^v2)E[v1].flip(v2);
      out.push_back(vec);
    }
    for (auto vec:out)invert(vec);
    return ;
  }
}
// int seq[505],to[505],tmp[505],id[505];
// bitset<505>E[505],ef[505],eg[505];
// vector<int>G[505],path;
// vector<vector<int>>out,ways;
// bool vis[505],used[505];
// bool dfs(int u,int t){
//   path.push_back(u);
//   if (u==t)return 1;
//   vis[u]=1;
//   for (auto v:G[u])if (!vis[v]&&dfs(v,t))return 1;
//   path.pop_back();
//   return 0;
// }

// // rep(i,1,n)cerr<<deg[i]<<" \n"[i==n];
//   if (k>70)return ;
//   rep(i,0,n+1)E[i].reset();
//   iota(seq+1,seq+n+1,1);
//   sort(seq+1,seq+n+1,[&](int x,int y){
//     return E[x].size()<E[y].size();
//   });
//   rep(i,1,n)to[seq[i]]=i;
//   rep(i,1,n)tmp[to[i]]=deg[i];
//   rep(i,1,n)deg[i]=tmp[i];
//   rep(i,0,m-1)E[to[u[i]]].set(to[v[i]]),E[to[v[i]]].set(to[u[i]]);
//   out={};
//   rep(i,1,n)while (E[i].count()!=deg[i]){
//     rep(j,0,n+1)G[j].clear();
//     int cnt=0;
//     rep(j,1,i-1)cnt+=E[i][j];
//     rep(p,cnt,cnt+n-i){
//       int c1=p-cnt,c2=(n-i)-c1;
//       rep(q,0,k-1)if (q<=c1&&k-1-q<=c2){
//         // cout<<i<<' '<<p<<' '<<p-q+(k-1-q)<<'\n';
//         G[p].push_back(p-q+(k-1-q));
//       }
//     }
//     // cout<<"!! "<<E[i].count()<<' '<<deg[i]<<' '<<n-i+cnt<<' '<<n<<'\n';
//     path={};
//     rep(j,0,n+1)vis[j]=0;
//     if (!dfs(E[i].count(),deg[i]))break;
//     rep(_,1,path.size()-1){
//       int u=path[_-1],v=path[_];
//       int c1=(u-v+k-1)/2,c2=k-1-c1;
//       vector<int>vec={i};
//       drep(j,n,i+1)if (E[i][j]&&c1){
//         vec.push_back(j),--c1;
//         if (!c1)break;
//       }
//       rep(j,i+1,n)if (!E[i][j]&&c2){
//         vec.push_back(j),--c2;
//         if (!c2)break;
//       }
//       assert(!c1),assert(!c2);
//       out.push_back(vec);
//       for (auto v1:vec)for (auto v2:vec)
//         if (v1^v2)E[v1].flip(v2);
//     }
//   }
//   // for (auto vec:out){
//   //   // cout<<"@ "<<vec.size()<<'\n';
//   //   for (auto v:vec)cout<<v<<' ';
//   //   cout<<'\n';
//   // }
//   // int cnt=0;
//   // rep(i,1,n)cnt+=deg[i]!=E[i].count();
//   // cout<<"!! "<<cnt<<' '<<k<<'\n';
//   // rep(i,1,n)if (deg[i]!=E[i].count())cout<<"???? "<<deg[i]<<' '<<E[i].count()<<'\n';
//   vector<int>go;
//   rep(i,1,n)if (deg[i]!=E[i].count())go.push_back(i);
//   if ((int)go.size()>k+2&&k!=3)return ;
//   if ((int)go.size()>20&&k==3)return ;
//   rep(i,1,n)if (deg[i]==E[i].count()&&(int)go.size()<k+2)go.push_back(i);
//   rep(i,1,n)used[i]=0,id[i]=0;
//   rep(i,0,n+1)ef[i].reset(),eg[i].reset();
//   for (auto v:go)used[v]=1;
//   for (auto v:go)rep(i,1,n)if (!used[i])deg[v]-=E[v][i];
//   sort(go.begin(),go.end(),[&](int x,int y){
//     return deg[x]>deg[y];
//   });
//   rep(i,0,go.size()-1)id[go[i]]=i;
//   // dfs0(go,0,k);
//   rep(i,0,go.size()-1)
//     rep(j,0,go.size()-1)
//       ef[i][j]=E[go[i]][go[j]];
//   for (auto v:go)cout<<deg[v]<<' '<<E[v].count()<<' '<<k<<'\n';
//   rep(i,0,go.size()-1){
//     vector<int>vc;
//     rep(j,i+1,go.size()-1)vc.push_back(j);
//     sort(vc.begin(),vc.end(),[&](int x,int y){
//       return deg[go[x]]==deg[go[y]]?x>y:deg[go[x]]>deg[go[y]];
//     });
//     assert((int)vc.size()>=deg[go[i]]);
//     rep(j,0,deg[go[i]]-1)eg[i][vc[j]]=eg[vc[j]][i]=1,--deg[go[vc[j]]];
//     deg[go[i]]=0;
//   }
//   rep(i,0,go.size()-1){
//     rep(j,0,go.size()-1)cout<<ef[i][j];
//     cout<<'\n';
//   }
//   cout<<'\n';
//   rep(i,0,go.size()-1){
//     rep(j,0,go.size()-1)cout<<eg[i][j];
//     cout<<'\n';
//   }
//   cout<<'\n';
//   // rep(i,1,n)if (deg[i]!=E[i].count()){
//   //   int cnt=0;
//   //   rep(j,1,n)if (deg[j]==E[j].count())cnt+=E[j][i];
//   //   cerr<<deg[i]-cnt<<' '<<E[i].count()-cnt<<' '<<cnt<<'\n';
//   // }
//   if ((int)out.size()<=p)
//     for (auto vec:out){
//       vector<int>real;
//       for (auto v:vec)real.push_back(seq[v]);
//       invert(real);
//     }
