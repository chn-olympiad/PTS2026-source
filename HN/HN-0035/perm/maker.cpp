#include<bits/stdc++.h>
using namespace std;
int main(){
    freopen("perm.in","w",stdout);
    int t=10;
    cout<<0<<" "<<t<<"\n";
    while(t--){
        int n=30000;
        vector<int>p;
        for(int i=0;i<n;i++)p.push_back(i);
        random_shuffle(p.begin(),p.end());
        cout<<n<<"\n";
        for(int i=0;i<n;i++)cout<<p[i]<<" ";
        cout<<"\n";
    }
}