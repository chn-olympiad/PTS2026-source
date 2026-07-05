#include<bits/stdc++.h>
using namespace std;
#define int long long
int C,t,n,m,a[505],b[505],fl;
vector<int> g,c;
bool ck(vector<int> t){
  for(int i=0;i<t.size();i++){
    if(t[i]!=b[i+1])return false;
  }
  return true;
}
void dfs(int u,vector<int> t,vector<int> c){
   if(fl)return;
  if(u==n-m+1){
    if(ck(t)){
      cout<<"Yes"<<endl;
      /*for(int i=0;i<t.size();i++){
        cout<<t[i]<<' ';
      }cout<<endl;*/
      for(int i=0;i<c.size();i++){
        cout<<c[i]<<' ';
      }
      cout<<endl;
      fl=1;
    }
    return;
  }
  /*if(c.size()==4&&c[0]==2&&c[1]==1&&c[2]==2&&c[3]==2){
    for(int i=0;i<t.size();i++){
        cout<<t[i]<<' ';
      }cout<<endl;
  }*/
  vector<int> t2=t;
  int b=t2[t2.size()-1];t2.pop_back();
  int a=t2[t2.size()-1];t2.pop_back();t2.push_back(0);
  for(int i=t2.size()-1;i>0;i--)t2[i]=t2[i-1];
  t2[0]=(a^b);
  c.push_back(2);
  dfs(u+1,t2,c);
  c.pop_back();

  vector<int> t1=t;
  b=t1[0];a=t1[1];
  for(int i=0;i<t1.size()-2;i++)t1[i]=t1[i+2];
  t1[t1.size()-2]=(a^b);
  t1.pop_back();
  c.push_back(1);
  dfs(u+1,t1,c);
  c.pop_back();
}
signed main(){
  freopen("night.in","r",stdin);
  freopen("night.out","w",stdout);
  scanf("%lld%lld",&C,&t);
  while(t--){
    fl=0;
    scanf("%lld%lld",&n,&m);
    for(int i=1;i<=n;i++){
        scanf("%lld",&a[i]);
        g.push_back(a[i]);
    }
    for(int i=1;i<=m;i++){
        scanf("%lld",&b[i]);
    }
    if(m==1){
        int ans=0;
        for(int i=1;i<=n;i++)ans=(ans^a[i]);
        if(ans!=b[1]){
            cout<<"No"<<endl;
        }
        else{
          cout<<"Yes"<<endl;
          for(int i=1;i<n;i++)cout<<"1"<<" ";
          cout<<endl;
        }
        g.clear();c.clear();
        memset(a,0,sizeof a);
        memset(b,0,sizeof b);
        continue;
    }
    dfs(1,g,c);
    if(!fl)cout<<"No"<<endl;
    memset(a,0,sizeof a);
    memset(b,0,sizeof b);
    g.clear();c.clear();
  }
  return 0;
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3
*/
/*
0 1
7 2
3 3 5 6 1 2 8
11 3
*/
