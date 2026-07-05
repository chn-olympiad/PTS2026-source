#include <bits/stdc++.h>

using namespace std;
using ll=long long;

const int kMaxN=3100,inf=1e9;

int C,t,n,k,dp[kMaxN],S,w[kMaxN],d[kMaxN];
string s;

int main(){
  freopen("string.in","r",stdin);
  freopen("string.out","w",stdout);
  ios::sync_with_stdio(0),cin.tie(0);
  for(cin>>C>>t;t--;){
    cin>>n>>k>>s;
    if(4<=C&&C<=6){
      if(n==1){
        cout<<"Impossible\n";
        continue;
      }
      fill(dp,dp+k+1,2e9);
      S=0;
      for(int i=1;S+=min(n-1,i),S<=k;i++){
        d[S]=i;
      }
      S=n*(n-1)/2;
      for(int i=n;S+=n-1,S<=k;i++){
        dp[S]=i,w[S]=S;
      }
      for(int i=1;i<=k;i++){
        S=0;
        for(int j=1;S+=min(j,n-1),S<=i;j++){
          dp[i-S]+1+j<dp[i]&&(dp[i]=dp[i-S]+1+j,w[i]=S);
        }
      }
      if(dp[k]<=inf){
        for(;k;){
          cout<<string(d[w[k]],'0'),k-=w[k],k&&(cout<<'1',0);
        }
        cout<<'\n';
      }else{
        cout<<"Impossible\n";
      }
    }else{

    }
  }
  return 0;
}
/*#include <bits/stdc++.h>#include <bits/stdc++.h>

using namespace std;
using ll=long long;

//in out ans

const int kMaxN=3100;

string x,y,s;

int c,t,n,k;

int main(int argc, char* argv[]) {
    ifstream fin(argv[1]);
    ifstream fin1(argv[2]);
    ifstream fin2(argv[3]);
fin>>c>>t;
for(int i=1;i<=t;i++){
fin1>>x,fin2>>y;fin>>n>>k>>s;
if((x=="Impossible")!=(y=="Impossible")){
    cout<<"WA"<<x<<y;break;
}
if(x!="Impossible"&&y!="Impossible"){bool f=0;
for(int i=0;i+n-1<x.size();i++){
    if(x.substr(i,n)==s){
        f=1;break;
    }
}if(!f){
    cout<<"WA not have S";break;
}int cnt=0;
for(int i=0;i<x.size();i++){
    for(int j=1;i+j-1<x.size();j++){
        cnt+=x.substr(i,j)<s;
    }
}if(cnt!=k){
    cout<<"WA cnt!=k"<<cnt<<' '<<k;break;
}if(x.size()>y.size()){
    cout<<"WA not min length"<<x.size()<<' '<<y.size();break;
}cout<<x.size()<<' '<<y.size()<<'\n';
}
}cout<<"All corect";
  return 0;
}

using namespace std;
using ll=long long;

const int kMaxK=3100,kMaxC=1300,inf=1e9,B=60;

int C,t,n,k,tr[kMaxC][2],c,u,z[kMaxC],g[kMaxC][2],fa[kMaxC],ma[kMaxC],o[kMaxK][2][kMaxC],cnt[kMaxK][2],O[kMaxK][2][kMaxC],CNT[kMaxK][2],SUM,MA,LA;
bool dp[kMaxK][2][kMaxC],G;
queue<int>q;
string s;


int main(){
  // freopen("string.in","r",stdin);
  // freopen("string.out","w",stdout);
  // ios::sync_with_stdio(0),cin.tie(0);
  for(cin>>C>>t;t--;){
    cin>>n>>k>>s,c=1,SUM=MA=0,LA=-1;
    for(int i=1;i<=n;i++){
      u=1;
      for(int j=i;j>=1;j--){
        !tr[u][s[j-1]-'0']&&(tr[u][s[j-1]-'0']=++c),u=tr[u][s[j-1]-'0'];
      }
      z[u]=i;
    }
    fa[1]=g[1][0]=g[1][1]=1;
    for(q.push(1);q.size();q.pop()){
      int a=q.front();
      for(int i=0;i<2;i++){
        if(tr[a][i]){
          fa[tr[a][i]]=g[fa[a]][i],g[a][i]=tr[a][i],q.push(tr[a][i]);
        }else{
          g[a][i]=g[fa[a]][i];
        }
      }
      ma[a]=max(z[a],ma[fa[a]]);
    }fill(cnt[0],cnt[k]+2,0);
    o[0][0][cnt[0][0]=1]=1,G=0;
    for(int i=1,J,L,P;!G&&SUM<30000000&&SUM!=LA;i++){
      MA=i,LA=SUM;
      for(int j=0;j<=k;j++){
        for(int l=0;l<2;l++){
          SUM+=cnt[j][l];
          for(int p=1;p<=cnt[j][l];p++){
            for(int m=0;m<2;m++){
              P=g[o[j][l][p]][m],ma[P]==n?J=j+n-1,L=1:(J=j+(s[ma[P]]=='1'?i:ma[P]),L=l);
              G|=J==k&&L,J<=k&&!dp[J][L][P]&&(dp[J][L][P]=1,O[J][L][++CNT[J][L]]=P);
            }
          }
        }
      }
      for(int j=0;j<=k;j++){
        for(int l=0;l<2;l++){
          cnt[j][l]=CNT[j][l],CNT[j][l]=0;
          for(int p=1;p<=cnt[j][l];p++){
            o[j][l][p]=O[j][l][p],dp[j][l][o[j][l][p]]=0;
          }
        }
      }
    }
    if(!G){
      cout<<"Impossible\n";
    }else{
      vector<pair<pair<int,int>,pair<bool,bool>>>Z[MA+2][k+2][2];
      fill(Z[0][0],Z[MA][k]+2,vector<pair<pair<int,int>,pair<bool,bool>>>(c+2,{{0,0},{0,0}}));
     fill(cnt[0],cnt[k]+2,0); o[0][0][cnt[0][0]=1]=1,G=0;
      for(int i=1,J,L,P;!G;i++){
        MA=i;
        for(int j=0;j<=k;j++){
          for(int l=0;l<2;l++){
            for(int p=1;p<=cnt[j][l];p++){
              for(int m=0;m<2;m++){
                P=g[o[j][l][p]][m],ma[P]==n?J=j+n-1,L=1:(J=j+(s[ma[P]]=='1'?i:ma[P]),L=l);
                G|=J==k&&L,J<=k&&!dp[J][L][P]&&(Z[i][J][L][P]={{J,o[j][l][p]},{l,m}},dp[J][L][P]=1,O[J][L][++CNT[J][L]]=P);
              }
            }
          }
        }
        for(int j=0;j<=k;j++){
          for(int l=0;l<2;l++){
          cnt[j][l]=CNT[j][l],CNT[j][l]=0;
            for(int p=1;p<=cnt[j][l];p++){
              o[j][l][p]=O[j][l][p],dp[j][l][o[j][l][p]]=0;
            }
          }
        }
      }
      for(int i=MA,j=k,l=1,p=o[k][1][1];i>=1;i--){
        auto t=Z[i][j][l][p];
        cout<<t.second.second,j=t.first.first,p=t.first.second,l=t.second.first;
      }
      cout<<'\n';
    }for(int i=1;i<=c;i++){
      tr[i][0]=tr[i][1]=z[i]=g[i][0]=g[i][1]=fa[i]=ma[i]=0;
    }
  }
  return 0;
}*/