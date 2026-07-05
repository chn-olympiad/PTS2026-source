#include<bits/stdc++.h>

using namespace std;
using bt=bitset<3001>;
using Bt=bitset<501>;

int n,k,test_id;
string s;

void solve(){
  cin>>n>>k>>s;
  s=" "+s;

  if(s==" 0"){
    cout<<"Impossible\n";
    return ;
  }

  vector<vector<int>> pos(n+2);
  for(int i=1; i<=n; i++){
    for(int j=1; j<=i; j++){
      int fg=0;
      for(int k=1; k+j-1<=i; k++){
        if(s[k]!=s[j+k-1]){
          fg=1;
          break;
        }
      }
      if(!fg){
        pos[i].emplace_back(i-j+1);
      }
    }
  }

  vector<vector<int>> A(n+1,vector<int>(2));
  auto B=A,C=A,D=A,E=A;
  for(int x=0; x<=n; x++){
    for(int o:{0,1}){
      A[x][o]=n+1;
      for(auto p:pos[x]){
        p=n-p;
        if(n-p+1>n){
          B[x][o]+=n-1;
          D[x][o]=1;
          continue;
        }
        if(s[n-p+1]-'0'==o){
          A[x][o]=min(A[x][o],p);
          continue;
        }
        if(s[n-p+1]-'0'<o){
          B[x][o]+=(n-p);
        }
        else{
          C[x][o]++;
          E[x][o]--;
          B[x][o]+=(n-p+1);
        }
      }
      if(s[1]-'0'==o) A[x][o]=min(A[x][o],n);
      else if(s[1]-'0'>o) C[x][o]++,B[x][o]++,E[x][o]--;
      A[x][o]=n-A[x][o]+1;
    }
  }

  /*
  vector<vector<int>> A(n+1,vector<int>(2)),B(n+1,vector<int>(2));
  for(int i=1; i<=n; i++){
    for(int o:{0,1}){
      for(int j=i; j<=n; j++){
        int fg=0;
        for(int k=j; k<=n; k++){
          if(s[k-j+i]!=s[k]){
            fg=1;
            break;
          }
        }
        if(fg) continue;

      }
    }
  }
  */
  if(count(s.begin()+1,s.end(),'0')==n){
    auto check=[&](int t){
      vector<vector<bt>> f(t+1,vector<bt>(n+1));
      auto g=f;
      f[0][0][0]=1;
      for(int i=1; i<=t; i++){
        for(int x=0; x<=n; x++){
          /*if(t==2&&i==2){
            cerr<<"dp "<<x<<" : ";
            for(int j=0; j<=k; j++) cerr<<f[i-1][x][j];
            cerr<<endl;
          }*/
          for(int o:{0,1}){
            int fg=D[x][o],mn=A[x][o];
            int dlt=B[x][o]+t*C[x][o]+i*E[x][o];
            //if(dlt>k) continue;
            /*if(t==6){
              cerr<<"at "<<i<<' '<<x<<' '<<o<<" : "<<mn<<' '<<dlt<<endl;
            }*/
            /*
            if(t==2){
              cerr<<"eee "<<i<<' '<<x.size()<<' '<<nxt.size()<<" : ";
              for(auto p:x) cerr<<p<<' ';
              cerr<<endl;
              cerr<<o<<' '<<dlt<<" : ";
              for(int j=0; j<=k; j++) cerr<<y[j];
              cerr<<endl;
            }
            */
            /*if(t==2&&i==2&&x==1){
              cerr<<"from "<<i<<' '<<o<<' '<<dlt<<' '<<mn<<' '<<fg<<endl;
              for(int j=0; j<=k; j++) cerr<<f[i-1][x][j];
              cerr<<endl;
            }*/
            f[i][mn]=(f[i][mn]|(f[i-1][x]<<dlt));
            g[i][mn]=(g[i][mn]|(g[i-1][x]<<dlt));
            if(fg){
              g[i][mn]=(g[i][mn]|(f[i-1][x]<<dlt));
            }
          }
        }
      }
      int F=-1,X,Y;
      for(int x=0; x<=n; x++){
        int dlt=0;

        /*
        if(t==6){
          cerr<<"at "<<x.size()<<" : ";
        }*/

        int fg=0;
        for(auto p:pos[x]){
          //if(t==6) cerr<<p<<' ';
          p=t-p+1;
          if(t-p+1==n) fg=1,dlt+=n-1;
          else dlt+=(t-p+1);
          //if(dlt>k) break;
        }
  /*
        if(t==6){
          cerr<<endl;
          cerr<<"dlt="<<dlt<<" : ";
          for(int i=0; i<=k; i++) if(y[i]) cerr<<i<<' ';
          cerr<<endl;
        }*/

        if(dlt>k) continue;
        if(g[t][x][k-dlt]){
          //cerr<<"ok at "<<t<<endl;
          F=1;
          X=x;
          Y=k-dlt;
          break;
        }
        if(fg&&f[t][x][k-dlt]){
          //cerr<<"ok at "<<t<<endl;
          F=0;
          X=x;
          Y=k-dlt;
          break;
        }
      }
      if(F==-1) return 0;
      return 1;
    };
    int L=n,R=n+k;
    while(L<R){
      int mid=(L+R)>>1;
      if(check(mid)) R=mid;
      else L=mid+1;
    }

    for(int t=L; t<=R; t++){
      if(t*(t+1)/2<k) continue;
      vector<vector<bt>> f(t+1,vector<bt>(n+1));
      auto g=f;
      f[0][0][0]=1;
      for(int i=1; i<=t; i++){
        for(int x=0; x<=n; x++){
          /*if(t==2&&i==2){
            cerr<<"dp "<<x<<" : ";
            for(int j=0; j<=k; j++) cerr<<f[i-1][x][j];
            cerr<<endl;
          }*/
          for(int o:{0,1}){
            int fg=D[x][o],mn=A[x][o];
            int dlt=B[x][o]+t*C[x][o]+i*E[x][o];
            //if(dlt>k) continue;
            /*if(t==6){
              cerr<<"at "<<i<<' '<<x<<' '<<o<<" : "<<mn<<' '<<dlt<<endl;
            }*/
            /*
            if(t==2){
              cerr<<"eee "<<i<<' '<<x.size()<<' '<<nxt.size()<<" : ";
              for(auto p:x) cerr<<p<<' ';
              cerr<<endl;
              cerr<<o<<' '<<dlt<<" : ";
              for(int j=0; j<=k; j++) cerr<<y[j];
              cerr<<endl;
            }
            */
            /*if(t==2&&i==2&&x==1){
              cerr<<"from "<<i<<' '<<o<<' '<<dlt<<' '<<mn<<' '<<fg<<endl;
              for(int j=0; j<=k; j++) cerr<<f[i-1][x][j];
              cerr<<endl;
            }*/
            f[i][mn]=(f[i][mn]|(f[i-1][x]<<dlt));
            g[i][mn]=(g[i][mn]|(g[i-1][x]<<dlt));
            if(fg){
              g[i][mn]=(g[i][mn]|(f[i-1][x]<<dlt));
            }
          }
        }
      }
      int F=-1,X,Y;
      for(int x=0; x<=n; x++){
        int dlt=0;

        /*
        if(t==6){
          cerr<<"at "<<x.size()<<" : ";
        }*/

        int fg=0;
        for(auto p:pos[x]){
          //if(t==6) cerr<<p<<' ';
          p=t-p+1;
          if(t-p+1==n) fg=1,dlt+=n-1;
          else dlt+=(t-p+1);
          //if(dlt>k) break;
        }
  /*
        if(t==6){
          cerr<<endl;
          cerr<<"dlt="<<dlt<<" : ";
          for(int i=0; i<=k; i++) if(y[i]) cerr<<i<<' ';
          cerr<<endl;
        }*/

        if(dlt>k) continue;
        if(g[t][x][k-dlt]){
          //cerr<<"ok at "<<t<<endl;
          F=1;
          X=x;
          Y=k-dlt;
          break;
        }
        if(fg&&f[t][x][k-dlt]){
          //cerr<<"ok at "<<t<<endl;
          F=0;
          X=x;
          Y=k-dlt;
          break;
        }
      }
      if(F==-1) continue;
      string ans;
      for(int i=t; i>0; i--){
        int flag=0;
        for(int x=0; x<=n; x++){
          for(int o:{0,1}){
            int fg=0,mn=i+1;
            int dlt=0;
            for(auto p:pos[x]){
              p=i-p;
              if(i-p+1>n){
                dlt+=(n-1);
                fg=1;
                continue;
              }
              if(s[i-p+1]-'0'==o){
                mn=min(mn,p);
                continue;
              }
              if(s[i-p+1]-'0'<o){
                dlt+=(i-p);
              }
              else{
                dlt+=(t-p+1);
              }
            }
            if(s[1]-'0'==o) mn=min(mn,i);
            else if(s[1]-'0'>o) dlt+=(t-i+1);
            mn=i-mn+1;
            if(Y<dlt) continue;
            if(mn!=X) continue;
            if(F==0&&f[i-1][x][Y-dlt]){
              F=0;
              X=x;
              Y-=dlt;
              flag=1;
              ans+=(char)('0'+o);
              break;
            }
            if(F==1&&g[i-1][x][Y-dlt]){
              F=1;
              X=x;
              Y-=dlt;
              flag=1;
              ans+=(char)('0'+o);
              break;
            }
            if(F==1&&fg&&f[i-1][x][Y-dlt]){
              F=0;
              X=x;
              Y-=dlt;
              flag=1;
              ans+=(char)('0'+o);
              break;
            }
          }
          if(flag) break;
        }
        assert(flag);
      }
      reverse(ans.begin(),ans.end());
      cout<<ans<<'\n';
      return ;
    }
    cout<<"Impossible\n";

    return ;
  }

  if(k<=500){
    for(int t=n; t<=k+n; t++){
      if(t*(t+1)/2<k) continue;
      vector<vector<Bt>> f(t+1,vector<Bt>(n+1));
      auto g=f;
      f[0][0][0]=1;
      for(int i=1; i<=t; i++){
        for(int x=0; x<=n; x++){
          /*if(t==2&&i==2){
            cerr<<"dp "<<x<<" : ";
            for(int j=0; j<=k; j++) cerr<<f[i-1][x][j];
            cerr<<endl;
          }*/
          for(int o:{0,1}){
            int fg=D[x][o],mn=A[x][o];
            int dlt=B[x][o]+t*C[x][o]+i*E[x][o];
            //if(dlt>k) continue;
            /*if(t==6){
              cerr<<"at "<<i<<' '<<x<<' '<<o<<" : "<<mn<<' '<<dlt<<endl;
            }*/
            /*
            if(t==2){
              cerr<<"eee "<<i<<' '<<x.size()<<' '<<nxt.size()<<" : ";
              for(auto p:x) cerr<<p<<' ';
              cerr<<endl;
              cerr<<o<<' '<<dlt<<" : ";
              for(int j=0; j<=k; j++) cerr<<y[j];
              cerr<<endl;
            }
            */
            /*if(t==2&&i==2&&x==1){
              cerr<<"from "<<i<<' '<<o<<' '<<dlt<<' '<<mn<<' '<<fg<<endl;
              for(int j=0; j<=k; j++) cerr<<f[i-1][x][j];
              cerr<<endl;
            }*/
            f[i][mn]=(f[i][mn]|(f[i-1][x]<<dlt));
            g[i][mn]=(g[i][mn]|(g[i-1][x]<<dlt));
            if(fg){
              g[i][mn]=(g[i][mn]|(f[i-1][x]<<dlt));
            }
          }
        }
      }
      int F=-1,X,Y;
      for(int x=0; x<=n; x++){
        int dlt=0;

        /*
        if(t==6){
          cerr<<"at "<<x.size()<<" : ";
        }*/

        int fg=0;
        for(auto p:pos[x]){
          //if(t==6) cerr<<p<<' ';
          p=t-p+1;
          if(t-p+1==n) fg=1,dlt+=n-1;
          else dlt+=(t-p+1);
          //if(dlt>k) break;
        }
  /*
        if(t==6){
          cerr<<endl;
          cerr<<"dlt="<<dlt<<" : ";
          for(int i=0; i<=k; i++) if(y[i]) cerr<<i<<' ';
          cerr<<endl;
        }*/

        if(dlt>k) continue;
        if(g[t][x][k-dlt]){
          //cerr<<"ok at "<<t<<endl;
          F=1;
          X=x;
          Y=k-dlt;
          break;
        }
        if(fg&&f[t][x][k-dlt]){
          //cerr<<"ok at "<<t<<endl;
          F=0;
          X=x;
          Y=k-dlt;
          break;
        }
      }
      if(F==-1) continue;
      string ans;
      for(int i=t; i>0; i--){
        int flag=0;
        for(int x=0; x<=n; x++){
          for(int o:{0,1}){
            int fg=0,mn=i+1;
            int dlt=0;
            for(auto p:pos[x]){
              p=i-p;
              if(i-p+1>n){
                dlt+=(n-1);
                fg=1;
                continue;
              }
              if(s[i-p+1]-'0'==o){
                mn=min(mn,p);
                continue;
              }
              if(s[i-p+1]-'0'<o){
                dlt+=(i-p);
              }
              else{
                dlt+=(t-p+1);
              }
            }
            if(s[1]-'0'==o) mn=min(mn,i);
            else if(s[1]-'0'>o) dlt+=(t-i+1);
            mn=i-mn+1;
            if(Y<dlt) continue;
            if(mn!=X) continue;
            if(F==0&&f[i-1][x][Y-dlt]){
              F=0;
              X=x;
              Y-=dlt;
              flag=1;
              ans+=(char)('0'+o);
              break;
            }
            if(F==1&&g[i-1][x][Y-dlt]){
              F=1;
              X=x;
              Y-=dlt;
              flag=1;
              ans+=(char)('0'+o);
              break;
            }
            if(F==1&&fg&&f[i-1][x][Y-dlt]){
              F=0;
              X=x;
              Y-=dlt;
              flag=1;
              ans+=(char)('0'+o);
              break;
            }
          }
          if(flag) break;
        }
        assert(flag);
      }
      reverse(ans.begin(),ans.end());
      cout<<ans<<'\n';
      return ;
    }
    cout<<"Impossible\n";
    return ;
  }

  auto ST=clock();

  int tot=0;
  for(int t=n; t<=k+n; t++){
    if(t*(t+1)/2<k) continue;
    if((clock()-ST)*1e3/CLOCKS_PER_SEC>500) break;
    vector<vector<bt>> f(t+1,vector<bt>(n+1));
    auto g=f;
    f[0][0][0]=1;
    for(int i=1; i<=t; i++){
      for(int x=0; x<=n; x++){
        /*if(t==2&&i==2){
          cerr<<"dp "<<x<<" : ";
          for(int j=0; j<=k; j++) cerr<<f[i-1][x][j];
          cerr<<endl;
        }*/
        for(int o:{0,1}){
          int fg=D[x][o],mn=A[x][o];
          int dlt=B[x][o]+t*C[x][o]+i*E[x][o];
          //if(dlt>k) continue;
          /*if(t==6){
            cerr<<"at "<<i<<' '<<x<<' '<<o<<" : "<<mn<<' '<<dlt<<endl;
          }*/
          /*
          if(t==2){
            cerr<<"eee "<<i<<' '<<x.size()<<' '<<nxt.size()<<" : ";
            for(auto p:x) cerr<<p<<' ';
            cerr<<endl;
            cerr<<o<<' '<<dlt<<" : ";
            for(int j=0; j<=k; j++) cerr<<y[j];
            cerr<<endl;
          }
          */
          /*if(t==2&&i==2&&x==1){
            cerr<<"from "<<i<<' '<<o<<' '<<dlt<<' '<<mn<<' '<<fg<<endl;
            for(int j=0; j<=k; j++) cerr<<f[i-1][x][j];
            cerr<<endl;
          }*/
          f[i][mn]=(f[i][mn]|(f[i-1][x]<<dlt));
          g[i][mn]=(g[i][mn]|(g[i-1][x]<<dlt));
          if(fg){
            g[i][mn]=(g[i][mn]|(f[i-1][x]<<dlt));
          }
        }
      }
    }
    int F=-1,X,Y;
    for(int x=0; x<=n; x++){
      int dlt=0;

      /*
      if(t==6){
        cerr<<"at "<<x.size()<<" : ";
      }*/

      int fg=0;
      for(auto p:pos[x]){
        //if(t==6) cerr<<p<<' ';
        p=t-p+1;
        if(t-p+1==n) fg=1,dlt+=n-1;
        else dlt+=(t-p+1);
        //if(dlt>k) break;
      }
/*
      if(t==6){
        cerr<<endl;
        cerr<<"dlt="<<dlt<<" : ";
        for(int i=0; i<=k; i++) if(y[i]) cerr<<i<<' ';
        cerr<<endl;
      }*/

      if(dlt>k) continue;
      if(g[t][x][k-dlt]){
        //cerr<<"ok at "<<t<<endl;
        F=1;
        X=x;
        Y=k-dlt;
        break;
      }
      if(fg&&f[t][x][k-dlt]){
        //cerr<<"ok at "<<t<<endl;
        F=0;
        X=x;
        Y=k-dlt;
        break;
      }
    }
    if(F==-1) continue;
    string ans;
    for(int i=t; i>0; i--){
      int flag=0;
      for(int x=0; x<=n; x++){
        for(int o:{0,1}){
          int fg=0,mn=i+1;
          int dlt=0;
          for(auto p:pos[x]){
            p=i-p;
            if(i-p+1>n){
              dlt+=(n-1);
              fg=1;
              continue;
            }
            if(s[i-p+1]-'0'==o){
              mn=min(mn,p);
              continue;
            }
            if(s[i-p+1]-'0'<o){
              dlt+=(i-p);
            }
            else{
              dlt+=(t-p+1);
            }
          }
          if(s[1]-'0'==o) mn=min(mn,i);
          else if(s[1]-'0'>o) dlt+=(t-i+1);
          mn=i-mn+1;
          if(Y<dlt) continue;
          if(mn!=X) continue;
          if(F==0&&f[i-1][x][Y-dlt]){
            F=0;
            X=x;
            Y-=dlt;
            flag=1;
            ans+=(char)('0'+o);
            break;
          }
          if(F==1&&g[i-1][x][Y-dlt]){
            F=1;
            X=x;
            Y-=dlt;
            flag=1;
            ans+=(char)('0'+o);
            break;
          }
          if(F==1&&fg&&f[i-1][x][Y-dlt]){
            F=0;
            X=x;
            Y-=dlt;
            flag=1;
            ans+=(char)('0'+o);
            break;
          }
        }
        if(flag) break;
      }
      assert(flag);
    }
    reverse(ans.begin(),ans.end());
    cout<<ans<<'\n';
    return ;
  }
  cout<<"Impossible\n";
  cerr<<k<<endl;
}

/*

0 1
1 1
1

0 1
3 9
101

0 1
4 17
1100

0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100

*/

int main(){

  freopen("string.in","r",stdin); freopen("string.out","w",stdout);

  cin.tie(0),cout.tie(0)->sync_with_stdio(false);

  int T;
  cin>>test_id>>T;
  while(T--) solve();

  return 0;
}
