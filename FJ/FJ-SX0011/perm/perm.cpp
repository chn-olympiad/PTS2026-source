#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {

    return;
}
/*int query(int l,int r){
    cout<<l<<' '<<r<<'\n';
    int o;cin>>o;return o;
}*/
vector<int> perm(int n) {
    vector<int> v,g;
    v.resize(n);g.resize(n);
    for(int i=0;i<n;i++) v[i]=g[i]=0;
    int ps=n-1;
    for(int i=0;i<n-1;i++){
        v[i]=query(i+1,n-1);
        if(!v[i]){ps=i;break;}
    }
    for(int i=n-1;i>ps;i--){
        v[i]=query(0,i-1);}
    for(int i=0;i<n;i++) g[v[i]]=1;
    int nw=n-1,l=0,r=n-1;
    while(v[l] || v[r]){
        if(v[l]>v[r]){
            int i=l+1;
            while(v[i]==v[l]){
                while(g[nw]) nw--;
                v[i]=nw--;i++;
            }l=i;
        }else{
            int i=r-1;
            while(v[i]==v[r]){
                while(g[nw]) nw--;
                v[i]=nw--;i--;
            }r=i;
        }
    }
    return v;
}
/*int main(){
    freopen("perm4.in","w",stdout);
    cout<<"0 2\n";
    cout<<300<<'\n';
    for(int i=1;i<=300;i++) cout<<i-1<<' '; cout<<'\n';
    cout<<300<<'\n';
    for(int i=1;i<=300;i++) cout<<300-i<<' '; cout<<'\n';
    return 0;
    vector<int> v=perm(6);
    for(auto i:v) cout<<i<<' ';
}*/

