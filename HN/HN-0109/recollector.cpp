#include<bits/stdc++.h>
#define mod 998244353
using namespace std;
int n,tot=0,siz[5005];
vector<int> v[5005];
vector<pair<int,long long> > leaves[5005];
long long dp[10005],l[10005];
long long power(long long a,long long b){
    long long ans=1;
    while(b){
        if(b&1)ans=ans*a%mod;
        a=a*a%mod;
        b>>=1;
    }
    return ans;
}
int dep[5005];
void dfs1(int x,int fa){
    siz[x]=1;
    dep[x]=dep[fa]+1;
    if(v[x].size()==1&&x!=1){
        leaves[x].push_back(make_pair(x,1));
        l[x]=1;
        return;
    }
    l[x]=0;
    //for(int i=0;i<v[x].size();i++){
      //  int to=v[x][i];
        //if(to!=fa){
          //  dfs1(to,x);
            //for(int j=0;j<leaves[to].size;j++){
              //  int lf=leaves[to][j].first;
                //long long p=leaves[to][j].second;
//                leaves[x].push_back(make_pair(lf,dep[lf]-dep[x]+1));
  //          }
    //    }
    //}
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int c,T;
    cin>>c>>T;
    while(T--){
        cin>>n;
        tot=n;
        for(int i=1;i<=n;i++)v[i].clear();
        bool tmp=1;
        for(int i=1;i<n;i++){
            int a,b;
            cin>>a>>b;
            if(a!=i||b!=i+1)tmp=0;
            v[a].push_back(b);
            v[b].push_back(a);
        }
        if(tmp){
            cout<<"0\n";
            continue;
        }
        dfs1(1,0);

    }
    return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
