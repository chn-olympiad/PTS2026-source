#include <bits/stdc++.h>
using namespace std;
const int N = 1e3+5;
int c,t;
int n,k;
vector<char>v;
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    while(t--){
        int cnt=0;
        v.clear();
        cin>>n>>k;
        for(int i=1;i<=n;i++){
            char x;
            cin>>x;
            v.push_back(x);
            if(x=='0')cnt++;
        }
        if(v.size()==cnt){
            int len=v.size();
            bool flag=0;
            while(pow(2,len)-1<k){
                len++;
                v.push_back('0');
            }
            if(pow(2,len)-1>=k){
                for(auto i : v){
                    cout<<i;
                }
                cout<<endl;
            }
        }
    }
    return 0;
}

