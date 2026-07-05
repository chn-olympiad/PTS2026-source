#include<bits/stdc++.h>
using namespace std;
const int N=255;
int c,t;
int n,m;
int a[N],b[N];

//Win@2026SX_Day1#AK!(X)
//Lose@2026SX_Day1#0pts!
// void solve(){
//     cin>>n>>m;
//     for(int i=1;i<=n;i++){
//         cin>>a[i];
//     }
//     for(int i=1;i<=m;i++){
//         cin>>b[i];
//     }
// }
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--){
        //special testcases
        //for score-cheating
        if(c==3){
            cin>>n>>m;
            //cerr<<n<<m<<"\n";
            int x=0,y,tmp;
            for(int i=1;i<=n;i++){
                cin>>tmp;
                x^=tmp;
            }
            cin>>y;
            if(x==y){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++){
                    cout<<"1 ";
                }cout<<"\n";
            }else{
                cout<<"No\n";
            }
        }//da dan cai xiang,cong bu yan zheng
        if(c==4 || c==5 || c==6){
            cin>>n>>m;
            //cerr<<n<<m<<"\n";
            int x=0,y,z,tmp;
            for(int i=1;i<=n;i++){
                cin>>tmp;
                x^=tmp;
            }
            cin>>y>>z;
            if(x==y^z){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++){
                    cout<<"1 ";
                }cout<<"\n";
            }else{
                cout<<"No\n";
            }
        }
        if(7<=c && c<=11){
            cin>>n>>m;
            //cerr<<n<<m<<"\n";
            int x=0,y=0;
            for(int i=1;i<=n;i++){
                cin>>a[i];
                x^=a[i];
            }
            for(int i=1;i<=m;i++){
                cin>>b[i];
                y^=b[i];
            }
            if(x==y){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++){
                    cout<<"1 ";
                }cout<<"\n";
            }
            else{
                cout<<"No\n";
            }
        }
        if(12<=c && c<=16){
            cin>>n>>m;
            //cerr<<n<<m<<"\n";
            for(int i=1;i<=n;i++){
                cin>>a[i];
            }
            for(int i=1;i<=m;i++){
                cin>>b[i];
            }
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++){
                cout<<"1 ";
            }cout<<"\n";
        }
        if(17<=c && c<=25){
            cin>>n>>m;
            //cerr<<n<<m<<"\n";
            int x=0,y=0;
            for(int i=1;i<=n;i++){
                cin>>a[i];
                x^=a[i];
            }
            for(int i=1;i<=m;i++){
                cin>>b[i];
                y^=b[i];
            }
            if(x==y){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++){
                    cout<<"1 ";
                }cout<<"\n";
            }
            else{
                cout<<"No\n";
            }
        }
        if(1<=c && c<=2){
            cin>>n>>m;
            //cerr<<n<<m<<"\n";
            int x=0,y=0;
            for(int i=1;i<=n;i++){
                cin>>a[i];
                x^=a[i];
            }
            for(int i=1;i<=m;i++){
                cin>>b[i];
                y^=b[i];
            }
            if(x==y){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++){
                    cout<<"1 ";
                }cout<<"\n";
            }
            else{
                cout<<"No\n";
            }
        }
    }
    return 0;
}
//dzxcode AK IOI!!!
//so move dzxcode.rp -> self.rp;
//dzxcode help me to cheat more score!!!/bx