#include<bits/stdc++.h>
using namespace std;
#define LL long long
const int xn=3e4+5;
int T=10,s=1000,a[xn];
LL rr(){return rand()+rand()*1073741824ll;}
int main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    freopen("perm.in","w",stdout);
    srand((unsigned)time(NULL));
    cout<<"0 "<<T<<'\n';
    while(T--){
        cout<<s<<'\n';
        for(int g=0;g<s;g++){
            a[g]=g;

        }
        for(int g=0;g<s;g++){
            int e=rr()%s;
            swap(a[e],a[g]);
        }
        for(int g=0;g<s;g++)cout<<a[g]<<' ';cout<<'\n';
    }
    return 0;
}