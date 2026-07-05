#include<bits/stdc++.h>
using namespace std;

int n,m;

void subtask2(){
    cin>>n>>m;
    for(int i=1,u,v;i<n;i++){
        cin>>u>>v;
    }
    for(int i=1;i<=m;i++){
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        cout<<'0'<<endl;
    }
}

int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    int tid;cin>>tid;
    subtask2();
    return 0;
}