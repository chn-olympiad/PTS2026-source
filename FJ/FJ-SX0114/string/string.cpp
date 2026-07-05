#include<bits/stdc++.h>
using namespace std;
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,t;
    cin>>c>>t;
    for(int i=1;i<=t;i++){
        int n,k;
        cin>>n>>k;
        string s;
        cin>>s;
        if(c>=4&&c<=6){
            int num=n-1;
            if(num>=k)
                cout<<s<<endl;
            else
                cout<<"Impossible"<<endl;
                continue;
        }
        if(c>=7&&c<=9){
            int num=n-1;
            int a=0;
            while(1){
             if(num<k){
                a++;
                num+=1+n;
             }
             if(num>=k)
             break;
            }
            for(int j=1;j<=a;j++){
                cout<<"0";
            }
            cout<<s<<endl;
            continue;
        }
        if(c>=10&&c<=12){
            int a1=0,a0=0;
            for(int j=0;j<=s.size()-1;j++){
                if(s[j]=='0') a0++;
                else a1++;
            }
            int num=a1+a0+a1*a0-1;
            int a=0;
            while(1){
             if(num<k){
                a++;
                num+=1+a1;
             }
             if(num>=k)
             break;
            }
            for(int j=1;j<=a;j++){
                cout<<"0";
            }
            cout<<s<<endl;
            continue;
        }
            cout<<"Impossible"<<endl;
    }
    return 0;
}
