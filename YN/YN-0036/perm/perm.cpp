#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

int c,t,a,n,b[30005];
int fa[999][999];
void init(int c, int t){
cin>>c>>t;a=t;
}
std::vector<int> perm(int n){
for(int l=0;i<n;l++){
    for(int r=l;i<n;r++){
        query(l,r);
        fa[l][r]=minn;

    }
}
}
int query(int l, int r){
for(int i=0;i<l;i++){
    minn=min(minn,a[i]);
}
for(int i=r+1;i<n;i++){
    minn=min(minn,a[i]);
}
return minn;
}
int main(){
    int minn=-100;
freopen("perm.in","r",stdin);
freopen("perm.out","w",stdout);
init(c,t);
for(int i=1;i<=a;i++){
cin>>n;
for(int i=0;i<n;i++)
    cin>>a[i];
perm(n);

}
}
