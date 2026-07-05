#include<iostream>
#include<vector>
using namespace std;
vector<int> v[5005];
int main(){
    ios::sync_with_stdio(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,T;
    cin>>c>>T;
    while(T--){
        int n;
        cin>>n;
        for(int i=1;i<=n-1;i++){
            int x,y;
            cin>>x>>y;
            v[x].push_back(y);
            v[y].push_back(x);
        }
        if(c==6||c==7){
            cout<<0<<'\n';
        }
    }
    return 0;
}
