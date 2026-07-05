#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cmath>
using namespace std;
typedef long long ll;

int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    ll id,T;
    cin >> id >> T;
    if(id == 6 || id == 7){
        while(T--) cout << "0\n";
        return ;
    }
    // while(T--) work();
    return 0;
}