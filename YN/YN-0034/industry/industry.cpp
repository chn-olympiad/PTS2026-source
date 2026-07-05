#include <bits/stdc++.h>
using namespace std;
const int N = 1e5+5;
const int M = 1e3+5;
int c;
int n;
int st,ed;
vector<int>v[M];
int k;
int f[M][M];
void solve()
{
    for(int i=1;i<=n;i++){
        queue<int>q;
        q.push(1);
        int cnt=2;
        while(q.size()){
            int x=q.front();
            q.pop();
            for(auto j : v[x]){
                f[i][j]=f[j][i]=++cnt;
                f[x][j]=f[j][x]=2;
//                cout<<x<<" "<<j<<" "<<f[x][j]<<endl;
                if(j==st||j==ed)continue;
                q.push(j);
            }
        }
}
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i=1;i<=n-1;i++){
        int x,y;
        cin>>x>>y;
        if(i==1)st=x;
        if(i==n-1)ed=y;
        v[x].push_back(y);
    }cout<<endl;
    solve();
    for(int i=1;i<=n;i++){
        f[i][i]=1;
    }
    cin>>k;
    for(int i=1;i<=k;i++){
        int x,y,ox,oy,r;
        cin>>x>>y>>ox>>oy>>r;
        if(f[x][y]<=r){
            cout<<1<<endl;
        }
        else{
            cout<<0<<endl;
        }
    }
    return 0;
}
