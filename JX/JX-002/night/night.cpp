#include<bits/stdc++.h>
using namespace std;
const int N=20,M=300;
int t,n,m,a[N],b[N],q[M],l,r,ta,tb,x;
bool tmp;
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>t>>t;
    while(t--){
        cin>>n>>m;
        if((n>20||m>20)&&m!=1){
            cout<<"No\n";
            continue;
        }
        x=0;
        for(int i=1;i<=n;i++)cin>>a[i],x^=a[i];
        tmp=(n==m);
        for(int i=1;i<=m;i++)cin>>b[i],tmp&=(a[i]==b[i]);
        if(m==1){
            if(x==b[1]){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++)cout<<"1 ";
                cout<<"\n";
            }
            else cout<<"No\n";
            continue;
        }
        if(tmp){
            cout<<"Yes\n\n";
            continue;
        }
        for(int i=0;i<(1<<(n-m));i++){
            l=140,r=139;
            for(int j=1;j<=n;j++)q[++r]=a[j];
            for(int j=0;j<n-m;j++){
                if(i&(1<<j)){
                    ta=q[r--],tb=q[r--];
                    q[--l]=ta^tb;
                }
                else{
                    ta=q[l++],tb=q[l++];
                    q[++r]=ta^tb;
                }
            }
            tmp=1;
            for(int j=l;j<=r;j++)tmp&=(q[j]==b[j-l+1]);
            if(tmp){
                cout<<"Yes\n";
                for(int j=0;j<n-m;j++)cout<<((i&(1<<j))?"2 ":"1 ");
                cout<<"\n";
                break;
            }
        }
        if(!tmp)cout<<"No\n";
    }
    return 0;
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3

0 1
3 2
3 4 2
6 3

*/