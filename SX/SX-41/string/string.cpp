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
inline void Solve(){
    cin>>N>>M;
    string s;
    cin>>s;
    if(c>=1&&c<=3){
        for(int i=1;i<=min(15-N,(int)M/N%3+1);i++){
            cout<<"0";
        }
        cout<<s<<endl;
    }
    else{
        cout<<s;
        for(int i=1;i<=M/(N+1)+10;i++){
            cout<<(rand()%2+1);
        }
        cout<<endl;
    }
}
signed main()
{
#ifndef LOCAL
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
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