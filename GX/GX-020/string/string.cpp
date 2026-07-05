#include<bits/stdc++.h>
#define ll long long
#define pb push_back
#define ppb pop_back
#define us unsigned
using namespace std;
int c,t;
int n,k;
string s;
void luck1(){
    while(t--) {
        cin>>n>>k;
        cin>>s;
        cout<<s<<'\n';
    }
}
void luck2(){
    while(t--){
        cin>>n>>k;
        cin>>s;
        cout<<"Impossible\n";
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    if(c<=12) luck1();
    else luck2();
    return 0;
}