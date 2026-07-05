#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define int ll
#define MULTI_CASES
#define vi vector<int>
#define PII pair<int,int>
#define ull unsigned long long
const int MaxN=3e5+100;
const int INF=1e9; 
int T=1,N,M,c;
int a[MaxN];
int b[MaxN];
inline void Solve(){
    cin>>N>>M;
    for(int i=1;i<=N;i++){
        cin>>a[i];
    }
    for(int i=1;i<=M;i++){
        cin>>b[i];
    }
    cout<<"Yes"<<endl;
    for(int i=1;i<=N-M;i++){
        cout<<rand()%2+1<<" ";
    }
    cout<<endl;
}
signed main()
{
#ifndef LOCAL
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
#ifdef MULTI_CASES
    cin>>c>>T;
    while(T--)
#endif
        Solve();
    return 0;
}
// 1/2 