#include<bits/stdc++.h>
using namespace std;
mt19937_64 _(chrono::steady_clock::now().time_since_epoch().count());
long long rnd(int r){
    return _()%r;
}
int main(){
    int C=4,t=10;
    cout<<C<<" "<<t<<"\n";
    while(t--){
        int n=100;
        cout<<n<<"\n";
        vector<int> a(n);
        for(int i=0;i<n;i++)a[i]=i;
        random_shuffle(a.begin()+(C==9||C==10),a.end(),rnd);
        for(int i=0;i<n;i++)cout<<a[i]<<" \n"[i==n-1];
    }
    return 0;
}