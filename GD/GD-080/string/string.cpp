#include<bits/stdc++.h>
using namespace std;
int id,T,n,K;
string str;
void solve(){
    cin>>n>>K>>str;
    for(int m=n;m<=15;++m)for(int S=0;S<(1<<m);++S){
        bool fl=false;
        for(int l=0;l<=m-n;++l){
            for(int k=0;k<n;++k){
                if((str[k]-'0')!=((S>>(m-1-(l+k)))&1))
                    break;
                if(k==n-1) fl=true;
            }
            if(fl==true) break;
        }
        if(fl==false) continue;
        int num=0;
        for(int l=0;l<m;++l)for(int r=l;r<m;++r){
            if(r-l+1>n) break;
            if(((S>>(m-1-r))&1)>str[r-l]-'0') break;
            if(((S>>(m-1-r))&1)<str[r-l]-'0'){num+=m-r;break;}
            if(r-l+1<n) ++num;
        }
        if(num==K){
            for(int i=0;i<m;++i) cout<<((S>>(m-1-i))&1);
            cout<<"\n";
            return ;
        }
    }
    cout<<"Impossible\n";
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false),cin.tie(nullptr),cout.tie(nullptr);
    cin>>id>>T;
    while(T--) solve();
    return 0;
}