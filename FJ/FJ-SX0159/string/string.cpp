#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
string s;
int c,t,n,k;
bool isa=1,isb=1,isc=1,isd=1;
void solve1(){
    for(int len=1;len<=15;len++){
        for(int i=0;i<(1<<len);i++){
            string res="";
            for(int j=0;j<len;j++){
                if((i>>j)&1) res+='1';
                else res+='0';
            }
            int cnt=0;
            for(int l=0;l<len;l++){
                string cur="";
                for(int r=l;r<=n;r++){
                    cur+=s[r];
                }
                if(cur<s){
                    cnt++;
                    if(cnt>k) break;
                }
                if(cnt>k) break;
            }
            if(cnt==k){
                cout<<res<<"\n";
                return;
            }
        }
    }
    cout<<"Impossible\n";
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>t;
    while(t--){
        cin>>n>>k>>s;
        s=" "+s;
        if(n>15) isa=0;
        for(int i=1;i<=n;i++){
            if(s[i]=='0')  isc=0;
            if(s[i]=='1') isb=0;
        }
        cout<<"Impossible\n";
    }
    return 0;
}
