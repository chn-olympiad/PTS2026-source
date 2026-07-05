#define mp std::make_pair
#define fo(i , x , y) for(int i = x ; i <= y ; i++)
#define go(i , x , y) for(int i = x ; i >= y ; i--)
#include <bits/stdc++.h>
using namespace std;
int c = 0 , T = 10;
int n = 100 , num[30005];
mt19937 rd(time(0));
signed main(){
    freopen("data.in" , "w" , stdout);
    cout << c << " " << T << "\n";
    fo(i , 1 , T){
        cout << n << "\n";
        fo(i , 1 , n) num[i] = i - 1;
        shuffle(num + 1 , num + 1 + n , rd);
        fo(i , 1 , n) cout << num[i] << " ";
        cout << "\n";
    }
}
