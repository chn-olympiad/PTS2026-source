#include <bits/stdc++.h>
using namespace std;
void slv(){
    int n,m;
    cin>>n>>m;
    vector<int>a(n);
    for(int i=0;i<n;i++)cin>>a[i];
    vector<int>b(m);
    for(int i=0;i<m;i++)cin>>b[i];
    if(m==1){
        int xora=0;
        for(int i:a)xora^=a[i];
        if(xora==b[0]){
            cout<<"Yes\n";
            for(int i=0;i<n-m;i++)cout<<"1 ";cout<<'\n';
        }else cout<<"No\n";
        return;
    }else if(n-m<=16){
        for(int i=0;i<(1<<(n-m));i++){
            vector<int>c=a;
            for(int j=0;j<n-m;j++){
                if(!((i>>j)&1)){
                    int t=c[0]^c[1];
                    c.erase(c.begin());
                    c.erase(c.begin());
                    c.push_back(t);
                }else{
                    int t=c[c.size()-1]^c[c.size()-2];
                    c.pop_back();
                    c.pop_back();
                    c.insert(c.begin(),t);
                }
            }
            if(c==b){
                cout<<"Yes\n";
                for(int j=0;j<n-m;j++)cout<<1+((i>>j)&1)<<(j==n-m-1?'\n':' ');
                return;
            }
        }
        cout<<"No\n";
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,tc;
    cin>>c>>tc;
    if(c<=3)while(tc--)slv();
    return 0;
}