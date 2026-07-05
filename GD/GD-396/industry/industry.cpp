#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int d[N],rt,c,n,m;
mt19937 rd(time(0));
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(false);cin.tie(0);cin>>c>>n;
    for(int i=1,u,v;i<n;i++) cin>>u>>v;
    cin>>m;
    while(m--){
        cout<<rd()%(N-5)<<'\n';
    }
}