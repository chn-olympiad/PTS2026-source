#include<bits/stdc++.h>
using namespace std;
mt19937 rd(random_device{}());
int main(){
    freopen("perm.in","w",stdout);
    cout<<0<<" "<<10<<"\n";
    for(int i=1;i<=10;i++){
        cout<<100<<"\n";
        vector<int> vec(100);
        for(int j=0;j<100;j++) vec[j]=99-j;
        //shuffle(vec.begin(),vec.end(),rd);
        for(int x:vec) cout<<x<<" ";
        cout<<"\n";
    }
}