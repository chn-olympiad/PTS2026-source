#include <bits/stdc++.h>
using namespace std;

int c,t,k,n;
string s,b,e;
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    while(t--){
        int s1=0,s2=2;
        cin>>n>>k>>s;
        int xx=0,yy=0;
        for(int i=0;i<n;i++){
            if (s[i]==1)xx++;
            else yy++;
        }
        for(int len=1;len<n;len++){
            for(int i=0;i+len-1<n;i++){
                bool f=1;
                for(int j=i;j<=i+len-1;j++){
                   if(s[j]>s[j-i]){
                        f=0;
                        break;
                   }
                }
                if(f)s1++;
                if(f && i==0)s2++;
            }
        }
        if(s1>k){
            cout<<"Impossible"<<endl;
            continue;
        }
        else if(s1==k){
            cout<<s<<endl;
            continue;
        }
        k-=s1;
        if(yy==n){
            int u=0;
            while(k!=0){
                if(k-s2>=0){
                    k-=s2;
                    if(u<n)s2++,u++;
                    s="0"+s;
                }
                else{
                    s="1"+s;
                    s2=1;
                    k-=s2;
                    s="0"+s;
                    u=1;
                }
            }

        }
        else if(yy==n){


        }else{



        }
        cout<<s<<endl;
    }
    return 0;
}
