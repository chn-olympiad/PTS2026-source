#include <bits/stdc++.h>
using namespace std;
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,t;
    cin>>c>>t;
    while(t--){
        int n,k;
        string s;

        cin>>n>>k;
        cin>>s;

        int pd=0;
        int pd1=0;
        for(int i=0;i<s.size();i++){
            if(s[i]=='1'){ pd=1; break; }
        }
        for(int i=0;i<s.size();i++){
            if(s[i]=='0'){ pd1=1; break; }
        }
        if(pd==0){
            if(k/n<n||(n==1&&k==1)) cout<<"Impossible\n";
            else if(n%2==0){
                long long shu=(k+((n-1)*(n-2)/2))/(n-1);
                if(shu>=0) cout<<string(shu,'0');
                else cout<<"Impossible";
                //for(int i=1;i<=shu;i++) cout<<0;
                //cout<<shu;
                cout<<"\n";
            }
            else if(n%2!=0){
                long long shu=(k+((n-1)*(n-2)/2))/(n-1)+n-1;
                if(shu>0) cout<<string(shu,'0');
                else cout<<"Impossible";
                //for(int i=1;i<=shu;i++) cout<<0;
                //cout<<shu;
                cout<<"\n";
            }
        }
        else if(pd1==0){
            if(n==1&&k==1) cout<<10;
            else if(k==0) cout<<string(n,'1');
            else {
                long long b=2LL*n+1;
                long long d=b*b+8LL*k;
                long long sd=sqrt(d);
                long long m=(sd/2-b);
                long long x=m/2;
                long long y=m-x;
                if(x<0||y<0) cout<<"Impossible\n";
                else {
                    cout<<string(x,'0')+string(n+1,'1')+string(y,'0');
                    cout<<"\n";
                }

            }





        }


    }




    return 0;
}
