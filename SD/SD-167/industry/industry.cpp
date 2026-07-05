#include<bits/stdc++.h>
using namespace std;
mt19937 rnd(time(0));
int c,n,u,v;
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin >> c >> n;
    for(int i = 1;i < n;i++){
        cin >> u >> v;
    }
    cin >> n;
    while(n--){
        cout << rnd() << '\n';
    }
    return 0;
}