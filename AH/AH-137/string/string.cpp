#include<bits/stdc++.h>
using namespace std;
int c,t;
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    while(t--){
        int n,k;
        string s;
        cin>>n>>k>>s;
        if(4<=c&&c<=6){
            int l=s.size();
            if(l*(l+1)/2-1>k)
                cout<<"Impossible\n";
            else{
                for(int i=1;i<=(k-(l*(l+1)/2-1))/(l-1);i++)
                    cout<<0;
                cout<<endl;
            }
        }
    }
    return 0;
}