#include<bits/stdc++.h>
using namespace std;
int n,k;
string s;
bool solve(int l,int r){
    for (int i=0;i<(1<<l);i++){
        for (int j=0;j<(1<<r);j++){
            int sum=0;
            int t=j*(1<<(n+l))+i;
            for (int k=0;k<n;k++){
                if (s[k]=='1') t+=(1<<(k+l));
            }
            for (int it=0;it<l+r+n;it++){
                for (int jt=it;jt<l+r+n;jt++){
                    bool xx=t&(1<<jt);
                    if (xx<s[jt-it]-'0'){
                        sum+=l+r+n-jt;
                        break;
                    }
                    if (jt-it==n-1||xx>s[jt-it]-'0'){
                        break;
                    }
                    sum++;
                }
            }
            if (sum==k){
                for (int it=0;it<l+r+n;it++){
                    bool x=t&(1<<it);
                    cout<<x;
                }
                return 1;
            }
        }
    }
    return 0;
}
void bl(){
    for (int i=0;i<=15-n;i++){
        for (int l=0;l<=i;l++){
            int r=i-l;
            if (solve(l,r)){
                    cout<<'\n';
                return;
            }
        }
    }
    cout<<"Impossible\n";
    return;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int C,T;
    cin>>C>>T;
    while (T--){
        cin>>n>>k>>s;
        if (n<=15){
            bl();
        }
    }
}
