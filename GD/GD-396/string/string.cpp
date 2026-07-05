#include<bits/stdc++.h>
using namespace std;
int c,t,n,k;
string s,a;
int main(){
    freopen("string.in","r",stdin);freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);cin.tie(0);cin>>c>>t;
    while(t--){
        cin>>n>>k>>s;
        bool is=0;
        for(int len=n;len<=15;len++){
            for(int S=0;S<1<<len;S++){
                for(int i=0;i<len;i++) a[i]='0'+(S>>i&1);
                bool fl=0;
                for(int i=0;i+n<=len;i++){
                    fl=1;
                    for(int j=i;j<i+n;j++)
                        if(a[j]!=s[j-i]){fl=0;break;}
                    if(fl) break;
                }
                if(!fl) continue;
                int tmp=k;
                for(int i=0;i<len;i++) for(int j=i;j<len&&j-i<n;j++){
                    if(a[j]<s[j-i]){tmp-=len-i;break;}
                    else if(a[j]>s[j-i]||j-i==n-1){tmp-=j-i;break;}
                }
                cout<<len<<' '<<tmp<<'\n';
                for(int i=0;i<len;i++) cout<<a[i];
                cout<<'\n';
                if(!tmp){
                    for(int i=0;i<len;i++) cout<<a[i];
                    cout<<'\n';is=1;
                    break;
                }
            }
            if(is) break;
        }
        if(!is) cout<<"Impossible\n";
    }
}