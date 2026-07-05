#include<bits/stdc++.h>
using namespace std;
#define LL long long
int T=5,s=5e3;
LL rr(){return rand()+rand()*1073741824ll;}
int main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    freopen("recollector.in","w",stdout);
    srand((unsigned)time(NULL));
    cout<<"0 "<<T<<'\n';
    while(T--){
        cout<<s<<'\n';
        for(int g=2;g<=s;g++){
            int e=rr()%(g-1)+1;
            cout<<1<<' '<<g<<'\n';
        }
    }
    return 0;
}