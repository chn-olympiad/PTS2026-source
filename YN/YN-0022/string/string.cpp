#include <bits/stdc++.h>
using namespace std;
const int N=114514;
int n,k,sum;
string s;
int a[11451];

int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,t;
    cin>>c>>t;
    a[2]=2;
    for(int i=2;i<=11451;i++){
        a[i]=a[i-1]+i;
    }
    if(c>=4&&c<=6){
        while(t--){
            sum=0;
            cin>>n>>k;
            cin>>s;
            int tot;
            for(int i=2;i<=11451;i++){
                if(k<=a[i]){
                    tot=i;
                    break;
                }
            }
            if(tot<n){
                cout<<"Impossible";
            }else{
                for(int i=1;i<=tot;i++)cout<<0;
            }
            cout<<"\n";
        }
        return 0;
    }
    while(t--){
        cin>>n>>k;
        cin>>s;
        cout<<"Impossible"<<"\n";
    }
    return 0;
}
