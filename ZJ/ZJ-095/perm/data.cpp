#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll N=3e4+10;
ll c,T,n,p[N];
int main(){
    ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    freopen("data.in","w",stdout);
    T=10;srand(time(0));
    cout<<c<<" "<<T<<"\n";
    while(T--){
        // n=rand()%10+1;
        // n=30000;
        n=100;
        for(int i=0;i<n;i++) p[i]=i;
        random_shuffle(p,p+n);
        int pos=rand()%n;
        sort(p,p+pos,greater<ll>());
        sort(p+pos,p+n);
        cout<<n<<"\n";
        for(int i=0;i<n;i++) cout<<p[i]<<" ";
        cout<<"\n";
    }
    return 0;
}
/*
g++ data.cpp -o data -O2

*/