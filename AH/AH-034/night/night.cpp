#include<iostream>
#include<cstdio>
#define N 1005
#define ll long long
using namespace std;
int c,T;
int n,m;
int a[N],b[N];
int path[N];
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>T;
    while(T--){
        cin>>n>>m;
        int xa=0,xb=0;
        for(int i=1;i<=n;i++){
            cin>>a[i];
            xa^=a[i];
        }
        for(int i=1;i<=m;i++){
            cin>>b[i];
            xb^=b[i];
        }
        if(xa!=xb){
            cout<<"No\n";
            continue;
        }
        cout<<"Yes\n";
        for(int i=1;i<n;i++){
            cout<<"1 ";
        }
        cout<<endl;
    }
    return 0;
}
