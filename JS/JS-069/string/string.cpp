#include<bits/stdc++.h>
#define int long long
#define mid (l+r>>1)
#define ls (p<<1)
#define rs (p<<1|1)
using namespace std;
const int N=255;
int C;
int n,m;
int a[N];
int b[N];
int CC(int n,int m){
    int ans=1;
    for(int i=1;i<=m;i++) ans=ans*(n+i-1)/i;
    return ans;
}
void work(){
    cin>>n>>m;
    string s;
    cin>>s;
    if(4<=C&&C<=6){
        int t=s.size();
        while(1){
            int sum=0;
            for(int i=1;i<s.size();i++) sum+=CC(t,i);
            cout<<sum<<'\n';
            if(sum>m){
                cout<<"Impossible\n";
                return;
            }else if(sum==m){
                for(int i=1;i<=t;i++) cout<<'0';
                cout<<'\n';
                return;
            }
        }
    }
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int T;
    cin>>C>>T;
    while(T--) work();
    return 0;
}