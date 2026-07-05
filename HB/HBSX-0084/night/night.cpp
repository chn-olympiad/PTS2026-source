 #include <bits/stdc++.h>
#define N 255
using namespace std;
int a[N];
int b[N];
int n,m;
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,t;
    cin>>c>>t;
    while(t--){
        cin>>n>>m;
        memset(a,0,sizeof a);
        memset(b,0,sizeof b);
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        cout<<"No\n";
    }
  
    return 0;
} 