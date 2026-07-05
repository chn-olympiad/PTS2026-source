#include<bits/stdc++.h>
using namespace std;
const int mod=1e9+7;
int main(){
    int kk=1,dd=1e9;
    for(int g=1;g<=dd;g++)kk=1ll*kk*g%mod;
    cout<<kk;
    return 0;
}